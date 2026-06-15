void blinkLEDPattern(unsigned long onTime, unsigned long offTime) {
  static unsigned long lastMillis = 0;
  static bool state = false;

  unsigned long now = millis();
  unsigned long interval = state ? onTime : offTime;

  if (now - lastMillis >= interval) {
    lastMillis = now;
    state = !state;
    digitalWrite(LED_PIN, state);
  }
}
