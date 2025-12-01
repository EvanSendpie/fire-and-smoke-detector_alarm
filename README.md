# Fire and Smoke Detector Alarm
Proyek ini adalah sistem keamanan sederhana berbasis Arduino yang berfungsi untuk mendeteksi keberadaan api dan kadar asap di udara. Sistem ini menggunakan sensor **MQ-2** untuk asap dan **Sensor Api (Flame Sensor)**, serta memberikan peringatan visual melalui **LCD I2C** dan peringatan suara melalui **Buzzer**.

## Fitur Utama
* **Prioritas Deteksi Api:** Menggunakan `Interrupt` untuk respon cepat terhadap api. Jika api terdeteksi, sistem akan memprioritaskan alarm api di atas deteksi asap.
* **Monitoring Asap:** Membaca kadar asap (PPM analog) secara *real-time*.
* **Indikator Visual:** Menampilkan status (AMAN, ASAP TERDETEKSI, AWAS ADA API) pada layar LCD 16x2.
* **Alarm Bertingkat:**
    * **Api:** Buzzer berbunyi terus menerus (High Alert).
    * **Asap:** Buzzer berbunyi dengan nada naik bertahap (Ramping PWM).
* **Booting Sequence:** Terdapat jeda *warm-up* sensor selama 5 detik saat dinyalakan.

## Komponen yang Dibutuhkan
1.  **Arduino Uno** (atau kompatibel seperti Nano/Mega)
2.  **Sensor Gas/Asap MQ-2**
3.  **Sensor Api (IR Flame Sensor)**
4.  **LCD 16x2** dengan modul **I2C**
5.  **Buzzer** (Pasif/Aktif - *Code support PWM*)
6.  Kabel Jumper & Breadboard

## Skema Rangkaian (Wiring)

Pastikan merangkai komponen sesuai dengan pin yang didefinisikan dalam kode:

| Komponen | Pin Komponen | Pin Arduino | Keterangan |
| :--- | :--- | :--- | :--- |
| **MQ-2** | A0 (Analog) | **A0** | Input Analog Asap |
| **Flame Sensor** | D0 (Digital) | **D2** | Input Interrupt (Wajib Pin 2/3 pada Uno) |
| **Buzzer** | Positive (+) | **D9** | Output PWM |
| **LCD I2C** | SDA | **A4** (atau SDA) | I2C Data |
| **LCD I2C** | SCL | **A5** (atau SCL) | I2C Clock |
| **Power** | VCC / GND | 5V / GND | Sumber daya |

> **Catatan:** Sensor Api dikonfigurasi menggunakan `INPUT_PULLUP`. Pastikan sensor api anda mengeluarkan logika **LOW** saat mendeteksi api (Active Low).

## Library yang Diperlukan

Sebelum meng-upload kode, pastikan kamu sudah menginstal library berikut melalui **Arduino IDE Library Manager**:

* **LiquidCrystal_I2C** 

## Cara Penggunaan

1.  Rakit komponen sesuai skema rangkaian.
2.  Buka file `.ino` di Arduino IDE.
3.  Pastikan *Board* dan *Port* sudah sesuai.
4.  Install library `LiquidCrystal_I2C` jika belum ada.
5.  Upload kode ke Arduino.
6.  Tunggu proses *Booting* (5 detik).
7.  Sistem siap digunakan!

## Penjelasan Kode Singkat

* **Interrupt (`attachInterrupt`):** Pin 2 dipantau secara khusus. Jika ada perubahan sinyal (CHANGE) dari sensor api, fungsi `cekStatusApi` akan langsung dijalankan tanpa menunggu *looping* selesai, membuat deteksi api sangat responsif.
* **Logic Prioritas:**
    ```cpp
    if (dataApi == LOW) { ... } // Cek Api (Prioritas Tertinggi)
    else if (dataAsap > batasAsap) { ... } // Cek Asap
    else { ... } // Aman
    ```
* **Threshold:** Batas toleransi asap diatur pada variabel `batasAsap = 400`. Anda bisa mengubah nilai ini sesuai sensitivitas yang diinginkan.

## Dokumentasi
<img width="746" height="576" alt="schematic" src="https://github.com/user-attachments/assets/9a7ecf41-d7d6-4194-b3c7-948f47076742" />

Berikut adalah hasil implementasinya
![IMG_4598](https://github.com/user-attachments/assets/4fd0a5af-c981-49e1-9d7e-aae831b70f11)
![IMG_4597](https://github.com/user-attachments/assets/c257074f-0b6e-4282-ab9c-5742042c45e4)



---
