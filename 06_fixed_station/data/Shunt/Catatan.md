# Uji RIKA RK510-01 | 15 Desember 2026
Pengukuran DC di GPIO4 ESP32-S3 N8R2, 6 dB, OWON XDM1241. Tiap baris Serial Monitor mewakili 64 pembacaan. Koreksi tambahan dalam mV = 1,004602 × ADC + 10,568. Rentang referensi regresi 297,7–1547,1 mV. Titik kering 68 Ω berada di bawahnya. Satu referensi OWON per kondisi. Bias = rerata ADC dikurangi OWON. MAE akhir = rerata nilai absolut selisih setiap baris terkoreksi terhadap OWON. Desimal titik, pemisah tab.
Kering 68 Ω memakai revisi 0,2729 V. Untuk 75 Ω, 03008 dan 15008 ditafsirkan 0,3008 dan 1,5008 V. Baris awal sebelum sinyal muncul serta baris tumpang tindih dikeluarkan. Empat kelompok berurutan dari gambar 082336 + 082350, 082752, 083210 + 083223, 083111. Belum ada uji ADC terintegrasi 120 Ω.
## Pengukuran terpisah sebelum integrasi
Nilai nominal / resistansi terukur / tegangan shunt kering dan basah
- 68 Ω / 68,5 Ω / 273,2 dan 1362,6 mV
- 75 Ω / 75,5 Ω / 301,7 dan 1502,3 mV
- 120 Ω / 120,5 Ω / 480,8 dan 2390,7 mV
Uji ini membandingkan tegangan, belum menilai akurasi kelembapan tanah.