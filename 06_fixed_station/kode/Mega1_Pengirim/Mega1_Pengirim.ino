// Mega 1: D16/TX2 -> DI, D17/RX2 <- RO, D8 -> DE dan /RE.
#include <Arduino.h>
#include <stdio.h>
#include <string.h>

const byte PIN_ARAH = 8;
unsigned long nomor = 0;

void setup() {
  pinMode(PIN_ARAH, OUTPUT);
  digitalWrite(PIN_ARAH, LOW);
  Serial.begin(115200);
  Serial2.begin(4800, SERIAL_8N1);
}

bool tungguPong(const char* harapan) {
  const unsigned long mulai = millis();
  char baris[24];
  size_t panjang = 0;
  bool terlaluPanjang = false;

  while (millis() - mulai < 500) {
    if (!Serial2.available()) continue;
    char c = Serial2.read();
    if (c == '\n') {
      baris[panjang] = '\0';
      if (!terlaluPanjang && strcmp(baris, harapan) == 0) return true;
      panjang = 0;
      terlaluPanjang = false;
    } else if (panjang < sizeof(baris) - 1) {
      baris[panjang++] = c;
    } else {
      terlaluPanjang = true;
    }
  }
  return false;
}

void loop() {
  ++nomor;
  char harapan[24];
  snprintf(harapan, sizeof(harapan), "PONG %lu", nomor);

  digitalWrite(PIN_ARAH, HIGH);
  Serial2.print("PING ");
  Serial2.print(nomor);
  Serial2.write('\n');
  Serial2.flush();  // Tunggu bit terakhir keluar sebelum kembali menerima.
  digitalWrite(PIN_ARAH, LOW);

  Serial.print("TX: PING ");
  Serial.println(nomor);
  if (tungguPong(harapan)) {
    Serial.print("RX: ");
    Serial.println(harapan);
  } else {
    Serial.println("TIMEOUT: balasan yang sesuai belum diterima.");
  }
  delay(1000);
}
