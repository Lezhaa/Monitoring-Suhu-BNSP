# Sistem Monitoring Suhu Berbasis IoT (IoT-Based Temperature Monitoring System)

[![PlatformIO](https://img.shields.io/badge/Platform-Arduino%20(ESP32)-00979D?style=for-the-badge&logo=arduino)](https://www.arduino.cc/)
[![Cloud Platforms](https://img.shields.io/badge/Cloud-ThingSpeak%20%7C%20Firebase-FF5722?style=for-the-badge&logo=firebase)](https://thingspeak.com/)
[![Sensor](https://img.shields.io/badge/Sensor-DS18B20-000000?style=for-the-badge&logo=adafruit)](https://www.maximintegrated.com/en/products/sensors/DS18B20.html)
[![License](https://img.shields.io/badge/License-MIT-blue.svg?style=for-the-badge)](LICENSE)

Proyek ini adalah implementasi sistem monitoring suhu real-time berbasis **Internet of Things (IoT)** menggunakan mikrokontroler **ESP32** dan sensor suhu **DS18B20**. Data suhu yang dikumpulkan akan dikirimkan secara simultan ke dua platform cloud: **ThingSpeak** untuk visualisasi data dan **Firebase Realtime Database** untuk penyimpanan dan integrasi aplikasi.

Fitur utama dari proyek ini adalah dukungan untuk pembaruan firmware **Over-The-Air (OTA)**, yang memungkinkan pembaruan kode tanpa perlu menghubungkan perangkat secara fisik melalui kabel USB.

## Fitur Utama

*   **Monitoring Suhu Real-Time**: Menggunakan sensor suhu digital **DS18B20** untuk pembacaan suhu yang akurat.
*   **Konektivitas WiFi**: Menggunakan modul WiFi internal ESP32 untuk koneksi internet.
*   **Dual Cloud Integration**:
    *   Mengirim data suhu ke **ThingSpeak** untuk visualisasi dashboard dan analisis data.
    *   Mengirim data suhu ke **Firebase Realtime Database** untuk integrasi dengan aplikasi mobile atau web dashboard kustom.
*   **Over-The-Air (OTA) Update**: Memungkinkan pembaruan firmware secara nirkabel melalui jaringan WiFi, mempermudah pemeliharaan dan pengembangan.
*   **Interval Pengiriman Data**: Data dikirimkan setiap **40 detik** (dapat dikonfigurasi).

## Kebutuhan Hardware

Untuk menjalankan proyek ini, Anda memerlukan komponen-komponen berikut:

| Komponen | Deskripsi |
| :--- | :--- |
| **Mikrokontroler** | ESP32 Development Board (misalnya, ESP32 DevKitC) |
| **Sensor Suhu** | DS18B20 Digital Temperature Sensor |
| **Resistor** | Resistor Pull-up 4.7 kΩ (untuk sensor DS18B20) |
| **Kabel** | Kabel Jumper dan Kabel Micro USB (untuk pemrograman awal) |

## Skema Pengkabelan (Wiring Diagram)

Sensor DS18B20 harus dihubungkan ke ESP32 dengan konfigurasi berikut:

| Pin DS18B20 | Pin ESP32 | Keterangan |
| :--- | :--- | :--- |
| **VCC** | 3.3V | Catu daya |
| **GND** | GND | Ground |
| **DATA** | GPIO 15 | Pin data (membutuhkan resistor pull-up 4.7 kΩ ke VCC) |

**Catatan**: Pastikan resistor pull-up 4.7 kΩ terhubung antara pin **DATA** dan **VCC** pada sensor DS18B20.

## Konfigurasi Proyek

Sebelum mengunggah kode, Anda perlu memodifikasi bagian konfigurasi di file `main.cpp`.

1.  **Konfigurasi WiFi**:
    Ganti `namaWifi` dan `passwordWifi` dengan kredensial jaringan WiFi Anda.

    ```cpp
    // KONFIGURASI JARINGAN
    const char* namaWifi = "NUR3"; // Ganti dengan nama WiFi Anda
    const char* passwordWifi = "nur3190726"; // Ganti dengan password WiFi Anda
    ```

2.  **Konfigurasi ThingSpeak**:
    Ganti `kunciThingspeak` dengan **Write API Key** dari Channel ThingSpeak Anda.

    ```cpp
    // Konfigurasi Thingspeak
    const char* alamatThingspeak = "https://api.thingspeak.com/update";
    const char* kunciThingspeak = "DR0GVZMYV6BNYQXM"; // Ganti dengan Write API Key Anda
    ```

3.  **Konfigurasi Firebase**:
    Ganti `hostFirebase` dengan URL Realtime Database Firebase Anda.

    ```cpp
    // Konfigurasi Firebase
    const char* hostFirebase = "iot-monitoring-suhu-cabb5-default-rtdb.asia-southeast1.firebasedatabase.app"; // Ganti dengan Host Firebase Anda
    ```

4.  **Konfigurasi OTA**:
    Anda dapat mengubah `ArduinoOTA.setHostname` dan `ArduinoOTA.setPassword` untuk keamanan.

    ```cpp
    // Hostname OTA
    ArduinoOTA.setHostname("esp32-sensor-suhu");
    
    // Password OTA
    ArduinoOTA.setPassword("ota123"); // Ganti dengan password OTA yang kuat
    ```

## Instalasi dan Unggah Kode

1.  **Lingkungan Pengembangan**: Pastikan Anda telah menginstal **Arduino IDE** atau **PlatformIO** dengan dukungan untuk board ESP32.
2.  **Instalasi Library**: Instal library yang diperlukan melalui Library Manager Arduino IDE:
    *   `OneWire`
    *   `DallasTemperature`
    *   `WiFi` (built-in)
    *   `HTTPClient` (built-in)
    *   `ESPmDNS` (built-in)
    *   `ArduinoOTA` (built-in)
3.  **Unggah Awal**: Hubungkan ESP32 ke komputer Anda dan unggah file `main.cpp` untuk pertama kalinya.
4.  **Pembaruan OTA**: Setelah unggahan awal, Anda dapat melakukan pembaruan firmware berikutnya secara nirkabel melalui fitur OTA.

## Struktur Kode

Kode utama berada di `main.cpp` dan dibagi menjadi beberapa bagian fungsional:

| Fungsi | Deskripsi |
| :--- | :--- |
| `sambungkanKeWifi()` | Menghubungkan ESP32 ke jaringan WiFi yang dikonfigurasi. |
| `kirimKeThingspeak(float suhu)` | Mengirim data suhu ke ThingSpeak menggunakan HTTP GET request. |
| `kirimKeFirebase(float suhu)` | Mengirim data suhu ke Firebase Realtime Database menggunakan HTTP PATCH request dengan payload JSON. |
| `setupOTA()` | Menginisialisasi layanan Over-The-Air (OTA) untuk pembaruan firmware nirkabel. |
| `setup()` | Fungsi inisialisasi: memulai Serial, sensor, koneksi WiFi, dan OTA. |
| `loop()` | Fungsi utama: menangani OTA dan membaca/mengirim data suhu setiap interval yang ditentukan. |

## Kontribusi

Jika Anda ingin berkontribusi pada proyek ini, silakan ajukan **Pull Request** atau buka **Issue** untuk melaporkan bug atau menyarankan fitur baru.

## Lisensi

Proyek ini dilisensikan di bawah **Lisensi MIT**. Lihat file [LICENSE](LICENSE) untuk detail lebih lanjut.
