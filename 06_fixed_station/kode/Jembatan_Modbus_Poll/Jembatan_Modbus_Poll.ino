const byte arah = 9;  // DE dan /RE terhubung ke D9

void setup() {
  pinMode(arah, OUTPUT);
  digitalWrite(arah, LOW);
  Serial.begin(4800, SERIAL_8N1);   // USB ke Modbus Poll
  Serial3.begin(4800, SERIAL_8N1);  // MAX485 ke sensor
  Serial.setTimeout(200);
}

void loop() {
  while (Serial3.available() > 0) {
    Serial.write(Serial3.read());   // balasan biner ke PC
  }
  if (Serial.available() == 0) return;

  byte pesan[8];
  size_t n = Serial.readBytes(pesan, sizeof(pesan));
  if (n != sizeof(pesan)) return;
  if (pesan[1] != 0x03 && pesan[1] != 0x06) return;

  digitalWrite(arah, HIGH);
  delayMicroseconds(10);
  Serial3.write(pesan, sizeof(pesan));
  Serial3.flush();                 // tunggu bit terakhir
  digitalWrite(arah, LOW);         // dengarkan sensor
}
