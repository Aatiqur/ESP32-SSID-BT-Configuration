void setupBLE() {
  const char *deviceName = "EZConnect-Device";
  Serial.print("Device name: ");
  Serial.println(deviceName);

  BLEDevice::init(deviceName);

  BLEServer *server = BLEDevice::createServer();
  server->setCallbacks(new ServerCallbacks());

  BLEService *service = server->createService(SERVICE_UUID);

  // ====== RX CHARACTERISTIC (WRITE ONLY) ======
  BLECharacteristic *rxCharacteristic = service->createCharacteristic(CHAR_UUID_RX, BLECharacteristic::PROPERTY_WRITE);
  rxCharacteristic->setCallbacks(new RXCallbacks());

  service->start();


}