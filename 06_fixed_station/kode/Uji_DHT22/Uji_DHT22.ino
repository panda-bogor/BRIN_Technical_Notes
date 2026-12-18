#include <DHT.h>
DHT sensor(42, DHT22);
void setup() {
  Serial.begin(115200);
  sensor.begin();
}
void loop() {
  delay(2500);
  float rh = sensor.readHumidity();
  float t = sensor.readTemperature();
  if (isnan(rh) || isnan(t)) {
    Serial.println("INVALID");
    return;
  }
  Serial.print(t, 1);
  Serial.print(",");
  Serial.println(rh, 1);
}
