# smart-soil-irrigation-arduino
Automated Arduino-based plant irrigation system using soil-moisture sensing and relay pump control.
# Smart Soil-Moisture Plant Irrigation System 

An automated microcontroller-based irrigation prototype built to prevent over-watering and conserve water by monitoring real-time soil moisture levels and triggering a water pump only when soil dryness crosses a calibrated threshold.

---

### ⚙️ Components Used
- **Microcontroller:** Arduino Uno (ATmega328P)
- **Sensor:** Capacitive / Resistive Soil Moisture Sensor
- **Actuator & Switching:** 5V Single-Channel Relay Module + Mini DC Submersible Water Pump
- **Power & Wiring:** Jumper wires, breadboard, 5V–9V DC power supply

---

### 🔄 How It Works
1. The **soil moisture sensor** continuously reads analog moisture levels (`A0`) from the plant soil.
2. The **Arduino Uno** maps and compares the reading against a calibrated dry-soil threshold.
3. When the soil drops below the moisture threshold, the Arduino triggers the **5V relay module** (`D7`) to switch ON the **DC water pump**.
4. Once sufficient moisture is restored, the relay automatically cuts power to the pump, preventing water waste and root rot.

---

### 📂 Repository Contents
- `irrigation.ino` — Arduino C++ source code
- `circuit_diagram.png` — Wiring schematic (Tinkercad / breadboard layout)
- `README.md` — Project overview and hardware specifications
