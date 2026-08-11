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
