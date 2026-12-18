#include <ModbusMaster.h>
const byte arah = 9;
ModbusMaster vane, anemo;

void kirim()  { digitalWrite(arah, HIGH); }
void terima() { digitalWrite(arah, LOW); }

void pasang(ModbusMaster &alat, byte id) {
  alat.begin(id, Serial3);
  alat.preTransmission(kirim);
  alat.postTransmission(terima);
}

void baca(ModbusMaster &alat, byte id, const char *satuan) {
  byte status = alat.readHoldingRegisters(0, 1);
  Serial.print("ID "); Serial.print(id);
  if (status == alat.ku8MBSuccess) {
    Serial.print(" = ");
    Serial.print(alat.getResponseBuffer(0) / 10.0, 1);
    Serial.println(satuan);
  } else {
    Serial.print(" gagal, kode 0x"); Serial.println(status, HEX);
  }
}

void setup() {
  pinMode(arah, OUTPUT); terima();
  Serial.begin(115200); Serial3.begin(4800, SERIAL_8N1);
  pasang(vane, 1); pasang(anemo, 3);
}

void loop() {
  baca(vane, 1, " deg"); delay(20);
  baca(anemo, 3, " m/s"); delay(1000);
}
