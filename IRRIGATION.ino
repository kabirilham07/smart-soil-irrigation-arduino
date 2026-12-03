/*
 * Smart Soil-Moisture Plant Irrigation System (v2.0 - Filtered & Fail-Safe)
 * Author: Ilham Kabir
 * Hardware: Arduino Uno, Capacitive/Resistive Soil Moisture Sensor (A0),
 *           5V Active-LOW Relay Module (D7), Status LEDs (D4, D5), Buzzer (D6)
 */

// --- Pin Definitions ---
const int MOISTURE_PIN   = A0;
const int RELAY_PIN      = 7;
const int GREEN_LED_PIN  = 4;  // Optimal hydration indicator
const int RED_LED_PIN    = 5;  // Dry soil / fault alert indicator
const int BUZZER_PIN     = 6;  // Audio warning on sensor fault or max runtime

// --- Calibration & Safety Constants ---
const int AIR_VALUE          = 850;    // Sensor reading in open dry air
const int WATER_VALUE        = 320;    // Sensor reading submerged in water
const int DRY_PERCENT_ON     = 35;     // Start pump below 35% soil moisture
const int WET_PERCENT_OFF    = 68;     // Stop pump once soil reaches 68%
const int FAULT_LOW_LIMIT    = 50;     // Short-circuit threshold
const int FAULT_HIGH_LIMIT   = 1015;   // Disconnected sensor threshold

// --- Filtering & Timing Parameters ---
const int NUM_SAMPLES               = 10;     // Moving-average window size
const unsigned long SAMPLE_INTERVAL = 500;    // Read sensor every 500 ms
const unsigned long MAX_PUMP_TIME   = 15000;  // 15-sec fail-safe cutoff

int sampleBuffer[NUM_SAMPLES];
int sampleIndex = 0;
long sampleSum = 0;
bool bufferFilled = false;

bool isWatering = false;
bool systemFault = false;
unsigned long lastSampleTime = 0;
unsigned long pumpStartTime = 0;

void setup() {
  pinMode(MOISTURE_PIN, INPUT);
  pinMode(RELAY_PIN, OUTPUT);
  pinMode(GREEN_LED_PIN, OUTPUT);
  pinMode(RED_LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  // Start with pump safely OFF (Active-LOW relay)
  digitalWrite(RELAY_PIN, HIGH);
  digitalWrite(GREEN_LED_PIN, LOW);
  digitalWrite(RED_LED_PIN, LOW);

  for (int i = 0; i < NUM_SAMPLES; i++) {
    sampleBuffer[i] = 0;
  }

  Serial.begin(9600);
  Serial.println(F("=== Smart Soil Irrigation Controller Initialized ==="));
}

void loop() {
  unsigned long currentMillis = millis();

  // 1. Non-blocking periodic sensor sampling
  if (currentMillis - lastSampleTime >= SAMPLE_INTERVAL) {
    lastSampleTime = currentMillis;

    int rawReading = analogRead(MOISTURE_PIN);

    // Sensor hardware integrity check
    if (rawReading <= FAULT_LOW_LIMIT || rawReading >= FAULT_HIGH_LIMIT) {
      triggerFault("Sensor disconnected or short-circuited!");
      return;
    } else if (systemFault) {
      systemFault = false;
      noTone(BUZZER_PIN);
      Serial.println(F("[INFO] Sensor connection restored."));
    }

    // Update circular moving-average filter
    sampleSum -= sampleBuffer[sampleIndex];
    sampleBuffer[sampleIndex] = rawReading;
    sampleSum += rawReading;
    sampleIndex = (sampleIndex + 1) % NUM_SAMPLES;
    if (sampleIndex == 0) bufferFilled = true;

    int count = bufferFilled ? NUM_SAMPLES : sampleIndex;
    int filteredRaw = sampleSum / count;

    // Convert filtered analog value into calibrated 0-100% moisture
    int moisturePercent = constrain(
      map(filteredRaw, AIR_VALUE, WATER_VALUE, 0, 100), 0, 100
    );

    // Hysteresis pump control
    if (!isWatering && moisturePercent <= DRY_PERCENT_ON) {
      startPump(currentMillis);
    } else if (isWatering && moisturePercent >= WET_PERCENT_OFF) {
      stopPump("Target hydration reached.");
    }

    // Update status LEDs
    digitalWrite(GREEN_LED_PIN, moisturePercent > DRY_PERCENT_ON ? HIGH : LOW);
    digitalWrite(RED_LED_PIN, moisturePercent <= DRY_PERCENT_ON ? HIGH : LOW);

    // Telemetry output
    Serial.print(F("Raw: "));
    Serial.print(rawReading);
    Serial.print(F(" | Filtered: "));
    Serial.print(filteredRaw);
    Serial.print(F(" | Moisture: "));
    Serial.print(moisturePercent);
    Serial.print(F("% | Pump: "));
    Serial.println(isWatering ? F("ON") : F("OFF"));
  }

  // 2. Fail-safe runtime guard (prevents overflow if sensor slips out)
  if (isWatering && (currentMillis - pumpStartTime >= MAX_PUMP_TIME)) {
    stopPump("Fail-safe timeout reached (15s max runtime).");
    tone(BUZZER_PIN, 1000, 400);
  }
}

void startPump(unsigned long now) {
  isWatering = true;
  pumpStartTime = now;
  digitalWrite(RELAY_PIN, LOW);
  Serial.println(F("[ACTION] Soil dry -> Water pump ACTIVATED."));
}

void stopPump(const char* reason) {
  isWatering = false;
  digitalWrite(RELAY_PIN, HIGH);
  Serial.print(F("[ACTION] Water pump STOPPED: "));
  Serial.println(reason);
}

void triggerFault(const char* errorMsg) {
  if (isWatering) stopPump("Emergency fault cutoff.");
  systemFault = true;
  digitalWrite(GREEN_LED_PIN, LOW);
  digitalWrite(RED_LED_PIN, HIGH);
  tone(BUZZER_PIN, 2000, 200);
  Serial.print(F("[FAULT] "));
  Serial.println(errorMsg);
}
