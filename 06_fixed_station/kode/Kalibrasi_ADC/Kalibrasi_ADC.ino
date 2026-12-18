const int ADC_PIN = 4, SAMPLES = 64;
void setup() {
  Serial.begin(115200);
  analogReadResolution(12);
  analogSetPinAttenuation(ADC_PIN, ADC_6db);
  Serial.println("Before_mV,After_mV");
}
void loop() {
  uint32_t total = 0;
  for (int i = 0; i < SAMPLES; i++) {
    total += analogReadMilliVolts(ADC_PIN);
    delay(2);
  }
  float v = total / (float)SAMPLES;
  float y = 1.004602f * v + 10.568f;
  Serial.print(v, 2);
  Serial.print(",");
  Serial.println(y, 2);
  delay(1000);
}
