// The treasure chest: a Seeed XIAO ESP32C3 that whispers "KT-CHEST" five times a second, very quietly.
// It sends nothing else, and it can't be connected to.
#include <BLEAdvertising.h>
#include <BLEDevice.h>

void setup() {
  BLEDevice::init("KT-CHEST");
  BLEDevice::setPower(ESP_PWR_LVL_N12);  // weak on purpose: "warm" should mean the same room
  BLEAdvertising *a = BLEDevice::getAdvertising();
#ifdef CONFIG_NIMBLE_ENABLED
  a->setAdvertisementType(BLE_GAP_CONN_MODE_NON);
#else
  a->setAdvertisementType(ADV_TYPE_NONCONN_IND);
#endif
  a->setMinInterval(320);  // x 0.625 ms = 200 ms
  a->setMaxInterval(336);
  BLEAdvertisementData d;
  d.setName("KT-CHEST");
  a->setAdvertisementData(d);
  a->setScanResponse(false);
  a->start();
}

void loop() { delay(10000); }
