# ESP32 Potentiometer LED Dimmer Project

This project demonstrates how to connect, wire, and interface a **Rotary Potentiometer** with an **ESP32 development board** using a solderless breadboard. It features an automated script that captures analog input values and maps them directly to high-speed hardware Pulse Width Modulation (PWM) duty cycles to dim or brighten an external LED smoothly.

---

## 🎛️ Component Overview & Pinout Reference

A **Potentiometer** is a variable resistor that acts as an adjustable voltage divider. It features an internal semicircular resistive track and a movable wiper arm that slides across it when you turn the knob dial. 

As the knob rotates, the physical distance between the wiper and the outer terminals shifts, changing the internal electrical resistance and outputting a fluid analog voltage stream.

### Pin Identification Guide:
* **Pin 1 (VCC):** Power supply input terminal. Connects directly to the ESP32 **3.3V** power pin.
* **Pin 2 (OUT / WIPER):** Variable analog voltage output pin. This streams fluid data directly to an ESP32 analog-to-digital converter (ADC) channel.
* **Pin 3 (GND):** Ground reference terminal. Connects directly to any common ESP32 Ground pin.

![Potentiometer Pinout Layout](https://encrypted-tbn0.gstatic.com/images?q=tbn:ANd9GcSHrRpF8QH_y00ALJqa10wCMqzuclEE75VPEOiiABs-cw&s=10)

---

## 🔌 Hardware Connection Matrix

> ⚠️ **WIRING NOTE:** To prevent short-circuit conditions, ensure the metal body of the potentiometer does not make physical contact with exposed component legs or bare jumper wire ends on your breadboard surface.

| Component Pin Label | ESP32 Target Pin | Pin Type | Wire Function |
| :---: | :---: | :---: | :--- |
| **Pin 1 (VCC)** | **3.3V** | Power | Feeds stable 3.3V DC into the resistive track |
| **Pin 2 (OUT / WIPER)** | **GPIO 34** | Analog Input | Streams split voltage values to ADC1 channel |
| **Pin 3 (GND)** | **GND** | Ground | Completes the reference return loop |
| **LED Anode (+)** | **GPIO 13** (via Resistor) | PWM Output | Receives variable duty cycle power lines |
| **LED Cathode (-)** | **GND** | Ground | Completes the independent light return loop |

---

## 📚 Software Dependencies

* **No External Libraries Required:** The ESP32 core software stack processes analog metrics and generates hardware-timed high-frequency PWM waves natively (`analogRead` and `ledcWrite` commands), meaning no third-party installations are necessary.

---

## 💻 Working Source Code

Copy and paste this clean script directly into your Arduino IDE workspace:

```cpp
#define POT_PIN 34  // Analog pin ADC1 connected to the center potentiometer pin
#define LED_PIN 13  // Digital GPIO pin connected to your external LED

// Setting up native ESP32 PWM constraints
#define PWM_FREQ       5000  // 5 kHz frequency keeps the LED completely flicker-free
#define PWM_CHANNEL    0     // Using hardware timer channel 0
#define PWM_RESOLUTION 8     // 8-bit resolution gives us a brightness scale of 0 to 255

void setup() {
  Serial.begin(115200);
  Serial.println(F("--- ESP32 Potentiometer LED Dimmer Starting ---"));

  // Configure input tracking for our analog wiper channel
  pinMode(POT_PIN, INPUT);

  // Initialize the ESP32 hardware PWM peripheral
  ledcSetup(PWM_CHANNEL, PWM_FREQ, PWM_RESOLUTION);
  ledcAttachPin(LED_PIN, PWM_CHANNEL);
}

void loop() {
  // Read raw analog values from potentiometer (0 = 0V, 4095 = 3.3V)
  int rawPotValue = analogRead(POT_PIN);

  // Map the 12-bit analog input (0-4095) down to the 8-bit PWM scale (0-255)
  int ledBrightness = map(rawPotValue, 0, 4095, 0, 255);

  // Output the duty cycle pulse to dim or brighten the physical hardware diode
  ledcWrite(PWM_CHANNEL, ledBrightness);

  // Print diagnostics to the monitor
  Serial.print(F("Knob Position: "));
  Serial.print(rawPotValue);
  Serial.print(F(" | Translated Brightness: "));
  Serial.println(ledBrightness);

  delay(30); // Fast 30ms refresh rate for smooth response tuning
}
```

---

## 🔍 Execution & Verification Instructions

1. Link your ESP32 board to your computer using a data-capable Micro-USB or USB-C cable.
2. In the Arduino IDE environment, verify your platform architecture target via **Tools > Board > ESP32** (e.g., *ESP32 Dev Module*).
3. Confirm your active connection port configuration under **Tools > Port**.
4. Press the **Upload** arrow icon to compile and flash the firmware block.
5. Open your built-in **Serial Monitor** tool (`Ctrl+Shift+M`) configured to **115200 baud**.
6. Rotate the physical potentiometer knob dial back and forth. You will see the log metrics react immediately on your screen as the external LED brightens and dims fluidly without flickering.
