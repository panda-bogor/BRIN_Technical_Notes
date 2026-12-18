# Fixed station tanah gambut

**Sehee · 18 Desember 2026 · Catatan pengembangan**

Prototipe dirancang untuk mengukur kelembapan dan temperatur tanah pada satu kedalaman. DHT22 memantau udara di dalam boks. Setiap catatan memuat langkah pemeriksaan, batas hasil dan referensi. Kode di sini merupakan program uji per subsistem.

## Indeks catatan teknis

| TN | Topik | Status terakhir |
| --- | --- | --- |
| [01](catatan/TN_01.md) | Koreksi ADC ESP32-S3 | Enam titik validasi pada papan uji |
| [02](catatan/TN_02.md) | RIKA 4–20 mA | Tiga shunt dibandingkan dengan multimeter, dua diuji pada ADC |
| [03](catatan/TN_03.md) | ID anemometer | Perubahan ID 2 ke 3 teramati, perlu cek ulang setelah siklus daya |
| [04](catatan/TN_04.md) | ID dan sudut wind vane | ID 1 merespons pada uji tunggal dan gabungan |
| [05](catatan/TN_05.md) | RIKA RS485 | Respons awal pada Mega, verifikasi ESP32-S3 masih diperlukan |
| [06](catatan/TN_06.md) | Sakelar MOSFET sisi positif | Rancangan satu kanal, nilai komponen belum final |
| [06A](catatan/TN_06A.md) | Modul JZ-MOS | Kontinuitas tanpa catu diperiksa, arus saat mati belum diukur |
| [07](catatan/TN_07.md) | DHT22 untuk udara dalam boks | Program tersedia, menunggu log pengukuran |
| [08](catatan/TN_08.md) | RS485 antara dua Mega | PING dan PONG teramati pada uji meja |
| [09](catatan/TN_09.md) | DS18B20 untuk temperatur tanah | Program tersedia, menunggu pembandingan dengan acuan |

## Menjalankan satu pengujian

1. Buka TN sesuai tujuan uji. Periksa tipe papan, pin, catu dan pustaka sebelum menyambungkan perangkat.
2. Buka satu berkas `.ino` di foldernya sendiri pada Arduino IDE. Pilih papan dan port yang sesuai. Untuk TN 08 gunakan satu sketch berbeda di tiap Mega.
3. Ikuti langkah pengujian pada TN. Simpan log beserta tanggal, identitas papan, versi program dan kondisi uji. Pisahkan data terukur dari perhitungan dan prediksi.

| Program | Papan | Keperluan |
| --- | --- | --- |
| [Kalibrasi_ADC](kode/Kalibrasi_ADC/Kalibrasi_ADC.ino) | ESP32-S3 | Membandingkan tegangan sebelum dan setelah koreksi |
| [Jembatan_Modbus_Poll](kode/Jembatan_Modbus_Poll/Jembatan_Modbus_Poll.ino) | Mega 2560 | Meneruskan permintaan FC03 dan FC06 sepanjang 8 byte |
| [Konfigurasi_ID_Anemometer](kode/Konfigurasi_ID_Anemometer/Konfigurasi_ID_Anemometer.ino) | Mega 2560 | Memeriksa ID atau menulis ID baru dengan perintah manual |
| [Baca_Dua_Sensor](kode/Baca_Dua_Sensor/Baca_Dua_Sensor.ino) | Mega 2560 | Membaca arah dan kecepatan angin |
| [Mega1_Pengirim](kode/Mega1_Pengirim/Mega1_Pengirim.ino) | Mega 2560 | Mengirim PING dan memeriksa PONG |
| [Mega2_Penjawab](kode/Mega2_Penjawab/Mega2_Penjawab.ino) | Mega 2560 | Menjawab PING dengan nomor yang sama |
| [Uji_DHT22](kode/Uji_DHT22/Uji_DHT22.ino) | ESP32-S3 | Membaca suhu dan kelembapan relatif udara |
| [Uji_DS18B20](kode/Uji_DS18B20/Uji_DS18B20.ino) | ESP32-S3 | Mendeteksi dan membaca satu probe temperatur |

**Sebelum integrasi** — GPIO4 dipakai bergantian pada uji ADC dan uji probe. Pindahkan jalur data probe ke GPIO bebas untuk penggunaan bersamaan. Pada pengujian angin, pisahkan sensor yang akan diubah alamatnya dan pastikan ID tujuan tersedia sebelum mengirim perintah tulis.

## Dokumen dan bukti

| Berkas | Keterangan |
| --- | --- |
| [Catatan PDF](dokumen/PDF/) dan [Word](dokumen/Word/) | TN 01–09, adendum 06A dan lampiran program RS485 |
| [ADC](data/ADC/) dan [shunt](data/Shunt/) | Rekaman serial, tabel TSV dan ringkasan pengukuran |
| [Sensor angin](data/Uji-AWS-Sehee.pdf) | Cuplikan pengujian Sehee dari halaman 3–6, 8–10 dan 12. Nomor halaman sumber dipertahankan |
| [Dua Mega](data/Uji-Mega.pdf) | Catatan uji komunikasi RS485 dua mikrokontroler |
| [Diagram blok R03](hardware/R03.pdf) | Rancangan awal sebelum penambahan probe DS18B20 |
| [Skematik](hardware/Skematik.pdf) dan [proyek KiCad](hardware/TA_Fixed_Station/) | Skematik dan pustaka simbol tersedia. Berkas papan masih kosong, sehingga belum ada layout siap fabrikasi |
| [Peta MOSFET](hardware/Peta_MOSFET_Draf.png) | Tata letak konseptual untuk satu kanal di PCB berlubang |
| [Arsip latihan PCB](hardware/arsip_pcb/) | Catatan latihan KiCad yang terpisah dari rancangan fixed station |

Pada salinan TN 03, TN 04 dan lampiran RS485, tautan AWS mengarah ke kode dan cuplikan pengujian Sehee di repositori ini. Teks asli dan penomoran dokumen dipertahankan.

[Indeks repositori](../README.md)
