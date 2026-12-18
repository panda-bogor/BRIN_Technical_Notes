#include <ModbusMaster.h>
const byte arah = 9, idLama = 2, idBaru = 3;
const uint16_t regID = 0x07D0;
ModbusMaster alat;
void kirim()  { digitalWrite(arah, HIGH); }
void terima() { digitalWrite(arah, LOW); }

void pilih(byte id) {
  alat.begin(id, Serial3);
  alat.preTransmission(kirim);
  alat.postTransmission(terima);
}

void cek(byte id) {
  pilih(id);
  byte s = alat.readHoldingRegisters(regID, 1);
  Serial.print("Target "); Serial.print(id);
  if (s == alat.ku8MBSuccess) {
    Serial.print(" isi register = ");
    Serial.println(alat.getResponseBuffer(0));
  } else {
    Serial.print(" status 0x"); Serial.println(s, HEX);
  }
}

void setup() {
  pinMode(arah, OUTPUT); terima();
  Serial.begin(115200); Serial3.begin(4800, SERIAL_8N1);
  Serial.println("L=cek lama, B=cek baru, U=ubah sekali");
}

void loop() {
  if (!Serial.available()) return;
  char c = Serial.read();
  if (c == 'L') cek(idLama);
  if (c == 'B') cek(idBaru);
  if (c != 'U') return;
  pilih(idLama);
  byte s = alat.writeSingleRegister(regID, idBaru);
  Serial.print("Status FC06 0x"); Serial.println(s, HEX);
  delay(300); cek(idBaru);
}
