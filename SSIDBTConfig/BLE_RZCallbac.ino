// ====== RX CALLBACK (ONLY STORE DATA) ======
class RXCallbacks : public BLECharacteristicCallbacks {
  void onWrite(BLECharacteristic *pCharacteristic) {
    receivedData = pCharacteristic->getValue();  // Arduino String
    newDataAvailable = true;                     // signal loop()
  }
};
