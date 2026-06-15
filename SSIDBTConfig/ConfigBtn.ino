void confingBtn() {
  static unsigned long pressStart = 0;
  static bool buttonActive = false;

  // BUTTON PRESSED
  if (digitalRead(BUTTON_PIN) == LOW) {

    if (!buttonActive) {
      pressStart = millis();
      buttonActive = true;
    }

    // LONG PRESS DETECTED
    if (millis() - pressStart >= LONG_PRESS_TIME) {
      Serial.println("BT ENABLE");

      if(whatToUse) BLEConfig();
      else startBluetoothConfig();
      //startBluetoothConfig();
      

      // reset state after use
      buttonActive = false;
      pressStart = 0;
    }

  } else {
    // BUTTON RELEASED BEFORE 3s
    buttonActive = false;
    pressStart = 0;
  }
}