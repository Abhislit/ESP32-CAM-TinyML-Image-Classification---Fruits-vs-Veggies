
// ESP32‑CAM Blink (GPIO 33, active‑LOW)
#ifndef LED_BUILTIN
#define LED_BUILTIN 33
#endif

void setup() {
  pinMode(LED_BUILTIN, OUTPUT);
}

void loop() {
  digitalWrite(LED_BUILTIN, LOW);   // ON
  delay(1000);
  digitalWrite(LED_BUILTIN, HIGH);  // OFF
  delay(1000);
}
