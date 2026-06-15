// ===== BLUETOOTH CONFIG =====
void startBluetoothConfig() {
  SerialBT.begin("ESP32_Setup");
 

  while (!SerialBT.available()) {
    delay(10);
    blinkLEDPattern(140,140);
  }
   blinkLEDPattern(150,150);
  
  String input = SerialBT.readString();
  input.trim();

  String ssid, pass;
  if (!parseCredentials(input, ssid, pass)) {
    SerialBT.end();
    return;
  }

  prefs.begin("wifi", false); // false as we want read and write
  prefs.putString("ssid", ssid);
  prefs.putString("pass", pass);
  prefs.end();

  SerialBT.end();
  delay(500);
  ESP.restart();
}
