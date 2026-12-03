# smart-soil-irrigation-arduino
# Smart Soil-Moisture Plant Irrigation System 

An automated Arduino-based irrigation controller that monitors real-time soil moisture, filters analog sensor noise, and regulates a water pump with LED status indicators and piezo buzzer safety alerts.

---

### ⚙️ Hardware & Pinout
- **Microcontroller:** Arduino Uno (ATmega328P)
- **Sensor:** Capacitive / Resistive Soil Moisture Sensor (`A0`)
- **Actuator:** 5V Active-LOW Relay Module (`D7`) + Mini DC Submersible Water Pump
- **Visual & Audio Alerts:**
  - **Green LED (`D4`):** Optimal soil hydration indicator
  - **Red LED (`D5`):** Dry soil / sensor fault indicator
  - **Piezo Buzzer (`D6`):** Audio alarm for sensor disconnect/short or 15-second pump timeout
- **Power & Prototyping:** Breadboard, jumper wires, 5V–9V DC power supply

---

### 🔄 System Operation
1. **Filtered Moisture Sensing:** Reads analog soil moisture (`A0`) every `500 ms` through a 10-sample moving-average filter and converts it to `0–100%`.
2. **Hysteresis Pump Control:** Switches the water pump **ON** (`D7`) at `<= 35%` moisture and turns it **OFF** at `>= 68%` moisture.
3. **LED & Buzzer Safety Protection:** Lights the **Green LED** when hydrated and the **Red LED** when dry. If the sensor disconnects or the pump runs continuously past the `15-second` fail-safe limit, pump power cuts off immediately and the **Piezo Buzzer** sounds an alert.

---

### 📂 Files
- `irrigation.ino` — Filtered & fail-safe Arduino C++ source code
- `README.md` — Project overview and hardware wiring

- `circuit_diagram.png` — Wiring schematic (Tinkercad / breadboard layout)
- `README.md` — Project overview and hardware specifications
