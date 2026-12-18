#include <OneWire.h>
#include <DallasTemperature.h>

constexpr uint8_t PIN_DQ = 4; // GPIO uji sementara
OneWire oneWire(PIN_DQ);
DallasTemperature sensor(&oneWire);
DeviceAddress probe;

void setup() {
  Serial.begin(115200);
  sensor.begin();
}

void loop() {
  if (!sensor.getAddress(probe, 0)) {
    Serial.println("Probe tidak terdeteksi");
  } else {
    sensor.requestTemperatures();
    float t = sensor.getTempC(probe);
    if (t == DEVICE_DISCONNECTED_C) {
      Serial.println("Baca gagal");
    } else {
      Serial.printf("Suhu: %.2f C\n", t);
    }
  }
  delay(1000);
}
