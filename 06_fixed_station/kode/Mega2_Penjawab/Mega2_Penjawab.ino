// Mega 2: D16/TX2 -> DI, D17/RX2 <- RO, D8 -> DE dan /RE.
#include <Arduino.h>
#include <string.h>

const byte PIN_ARAH = 8;
char baris[24];
size_t panjang = 0;
bool terlaluPanjang = false;

void setup() {
  pinMode(PIN_ARAH, OUTPUT);
  digitalWrite(PIN_ARAH, LOW);
  Serial.begin(115200);
  Serial2.begin(4800, SERIAL_8N1);
}

void jawabPing() {
  if (strncmp(baris, "PING ", 5) != 0) return;
  const char* nomor = baris + 5;
  if (*nomor == '\0' || strspn(nomor, "0123456789") != strlen(nomor)) return;

  delay(3);  // Beri Mega 1 waktu untuk beralih ke mode terima.
  digitalWrite(PIN_ARAH, HIGH);
  Serial2.print("PONG ");
  Serial2.print(nomor);
  Serial2.write('\n');
  Serial2.flush();
  digitalWrite(PIN_ARAH, LOW);

  Serial.print("RX: ");
  Serial.println(baris);
  Serial.print("TX: PONG ");
  Serial.println(nomor);
}

void loop() {
  while (Serial2.available()) {
    char c = Serial2.read();
    if (c == '\n') {
      baris[panjang] = '\0';
      if (!terlaluPanjang) jawabPing();
      panjang = 0;
      terlaluPanjang = false;
    } else if (panjang < sizeof(baris) - 1) {
      baris[panjang++] = c;
    } else {
      terlaluPanjang = true;
    }
  }
}
