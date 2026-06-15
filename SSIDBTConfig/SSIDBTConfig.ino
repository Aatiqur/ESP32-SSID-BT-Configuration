#include <WiFi.h>
#include <BluetoothSerial.h>
#include <Preferences.h>
#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>

// ====== SERVICE & RX UUID ======
#define SERVICE_UUID "6E400001-B5A3-F393-E0A9-E50E24DCCA9E"
#define CHAR_UUID_RX "6E400002-B5A3-F393-E0A9-E50E24DCCA9E"  // Read ONLY

bool deviceConnected = false;

// ====== SHARED DATA FOR loop() ======
String receivedData = "";
bool newDataAvailable = false;


bool whatToUse = 1;// 0 = Bt, 1 = BLE

#define LED_PIN 2
#define BUTTON_PIN 0
#define LONG_PRESS_TIME 3000  // 3 seconds

BluetoothSerial SerialBT;
Preferences prefs;

void setup() {
  Serial.begin(115200);
  setupBLE();
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);

  digitalWrite(LED_PIN, LOW);

  prefs.begin("wifi", true);
  String ssid = prefs.getString("ssid", "");
  String pass = prefs.getString("pass", "");
  prefs.end();
  WiFi.begin(ssid.c_str(), pass.c_str());

  Serial.print("Connecting to " + ssid);
  unsigned long t0 = millis();
  while (WiFi.status() != WL_CONNECTED) {
    if ((WiFi.status() != WL_CONNECTED) && ((millis() - t0) < 10000)) {
      Serial.print(".");
      blinkLEDPattern(1000, 200);
      delay(100);
    } else startBluetoothConfig();
  }
  Serial.println("\nConnected to WiFi!");
  digitalWrite(LED_PIN, LOW);
}

void loop() {
  confingBtn();
}
