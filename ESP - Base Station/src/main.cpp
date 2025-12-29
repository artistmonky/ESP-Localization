#include <Arduino.h>
#include <BLEDevice.h>
#include <BLEScan.h>

#define DEVICE_NAME "ESP32_NODE_B"
#define TARGET_NAME "ESP32_NODE_A"
#define rateLimit 5 // minimum allowed time between advertisement detections in milliseconds
BLEScan* pScan;

//TODO:
// 1. LED indication when advertising

class ScanCallbacks : public BLEAdvertisedDeviceCallbacks {
  void onResult(BLEAdvertisedDevice device) {
    if (device.getName() == TARGET_NAME) {

      static uint32_t lastLog = 0;
      uint32_t now = millis();

      // Rate limit
      if (now - lastLog < rateLimit) return;
      lastLog = now;

      Serial.print(now);
      Serial.print(",");
      // Serial.print(DEVICE_NAME);
      // Serial.print(",");
      // Serial.print(TARGET_NAME);
      // Serial.print(",");
      Serial.println(device.getRSSI());
    }
  }
};


void setup() {
  Serial.begin(115200);
  delay(2000); 
  //Serial.println("timestamp_ms,rssi");

  BLEDevice::init(DEVICE_NAME);

  // Set TX Power
  BLEDevice::setPower(ESP_PWR_LVL_P9);

  // Advertising
  BLEAdvertising* advertising = BLEDevice::getAdvertising();
  advertising->setMinInterval(32);  // 20 ms. Units are 0.625ms
  advertising->setMaxInterval(32);  // 20 ms

  advertising->setScanResponse(false);
  advertising->start();

  // Scanning
  pScan = BLEDevice::getScan();
  pScan->setAdvertisedDeviceCallbacks(new ScanCallbacks(), true);
  pScan->setActiveScan(true);

  // Scan window tuning (important)
  pScan->setInterval(10); // duration between scans in ms. This includes the window time.
  pScan->setWindow(10); // duration of scanning in ms
  
  pScan->start(0); // continuous scan. TODO: Read up on the overloads of this function
}

void loop() {
}

// // This line builds and flashes the ESP:
// // pio run --target upload

// // // This line monitors the serial output at the baud rate specified in platformio.ini:
// // // pio device monitor
