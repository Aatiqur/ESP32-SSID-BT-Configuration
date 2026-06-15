void BLEConfig() {
  // ====== ADVERTISING ======
  BLEAdvertising *adv = BLEDevice::getAdvertising();
  adv->addServiceUUID(SERVICE_UUID);
  adv->setScanResponse(true);
  adv->start();
  blinkLEDPattern(150, 150);

  Serial.println("BLE ready (RECEIVE ONLY)");

  while (1) {
    blinkLEDPattern(150, 150);
    if (newDataAvailable) {

      String input = receivedData;
      Serial.println(input);
      input.trim();

      String ssid, pass;
      if (!parseCredentials(input, ssid, pass)) {
        SerialBT.end();
        return;
      }

      prefs.begin("wifi", false);  // false as we want read and write
      prefs.putString("ssid", ssid);
      prefs.putString("pass", pass);
      prefs.end();

      delay(500);
      ESP.restart();
    }
  }
}