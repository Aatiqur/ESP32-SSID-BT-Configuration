// ====== SERVER CALLBACKS ======
class ServerCallbacks : public BLEServerCallbacks {
  void onConnect(BLEServer *pServer) {
    deviceConnected = true;
    Serial.println("BLE connected");
  }

  void onDisconnect(BLEServer *pServer) {
    deviceConnected = false;
    Serial.println("BLE disconnected");
    pServer->getAdvertising()->start();  // allow reconnect
  }
};