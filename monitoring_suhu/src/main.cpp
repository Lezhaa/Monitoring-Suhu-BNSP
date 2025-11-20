#include <Arduino.h>
#include <OneWire.h>
#include <DallasTemperature.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <ESPmDNS.h>
#include <WiFiUdp.h>
#include <ArduinoOTA.h>

// KONFIGURASI SENSOR 
#define PIN_SENSOR_SUHU 15

// Setup komunikasi onewire untuk sensor
OneWire kabelSatuKabel(PIN_SENSOR_SUHU);
DallasTemperature sensorSuhu(&kabelSatuKabel);

// KONFIGURASI JARINGAN
const char* namaWifi = "NUR3";
const char* passwordWifi = "nur3190726";

// KONFIGURASI PENGIRIMAN DATA
// Konfigurasi Thingspeak
const char* alamatThingspeak = "https://api.thingspeak.com/update";
const char* kunciThingspeak = "DR0GVZMYV6BNYQXM";

// Konfigurasi Firebase
const char* hostFirebase = "iot-monitoring-suhu-cabb5-default-rtdb.asia-southeast1.firebasedatabase.app";

// Variabel untuk mengatur interval pengiriman data
unsigned long waktuKirimSebelumnya = 0;
int intervalPengiriman = 40000; 

// FUNGSI KONEKSI WIFI
void sambungkanKeWifi() {
  Serial.print("Menghubungkan ke WiFi ");
  Serial.println(namaWifi);
  
  WiFi.begin(namaWifi, passwordWifi);
  
  int percobaan = 0;
  while (WiFi.status() != WL_CONNECTED && percobaan < 20) {
    delay(1000);
    Serial.print(".");
    percobaan++;
  }
  
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println(" Berhasil terhubung!");
    Serial.print("Alamat IP: ");
    Serial.println(WiFi.localIP());
  } else {
    Serial.println(" Gagal terhubung ke WiFi");
  }
}

// KIRIM DATA KE THINGSPEAK
void kirimKeThingspeak(float suhu) {
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    
    // Buat URL untuk mengirim data
    String url = String(alamatThingspeak);
    url += "?api_key=";
    url += kunciThingspeak;
    url += "&field1=" + String(suhu, 2);\
    
    http.begin(url);
    
    Serial.print("Mengirim data suhu ke Thingspeak... ");
    int kodeResponse = http.GET();
    
    if (kodeResponse == 200) {
      Serial.println("Berhasil!");
    } else {
      Serial.print("Gagal. Kode error: ");
      Serial.println(kodeResponse);
    }
    
    http.end();
  } else {
    Serial.println("WiFi terputus, mencoba menyambung ulang...");
    sambungkanKeWifi();
  }
}

// KIRIM DATA KE FIREBASE
void kirimKeFirebase(float suhu) {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("Tidak terhubung WiFi, tidak bisa kirim ke Firebase");
    return;
  }

  HTTPClient http;
  
  // Buat URL Firebase
  String url = "https://" + String(hostFirebase) + "/devices/esp32_device.json";
  
  // Buat data dalam format JSON
  String dataJson = "{";
  dataJson += "\"suhu\":" + String(suhu, 2);
  dataJson += ",\"waktu\":" + String(millis());
  dataJson += ",\"perangkat\":\"esp32_sensor_suhu\"";
  dataJson += ",\"versi_firmware\":\"1.1.0\""; 
  dataJson += ",\"interval_pengiriman\":" + String(intervalPengiriman);
  dataJson += "}";
  
  http.begin(url);
  http.addHeader("Content-Type", "application/json");
  
  Serial.print("Mengirim data ke Firebase... ");
  int kodeResponse = http.PATCH(dataJson);
  
  if (kodeResponse == 200) {
    Serial.println("Berhasil!");
  } else {
    Serial.print("Gagal. Kode: ");
    Serial.println(kodeResponse);
  }
  
  http.end();
}

// OTA UPDATE
void setupOTA() {
  ArduinoOTA.begin();
  
  // Hostname OTA
  ArduinoOTA.setHostname("esp32-sensor-suhu");
  
  // Password OTA
  ArduinoOTA.setPassword("ota123");
  
  ArduinoOTA.onStart([]() {
    String jenis;
    if (ArduinoOTA.getCommand() == U_FLASH) {
      jenis = "firmware";
    } else {
      jenis = "filesystem";
    }
    Serial.println("Memulai update " + jenis);
  });
  
  ArduinoOTA.onEnd([]() {
    Serial.println("\nUpdate selesai!");
    Serial.println("Perangkat akan restart otomatis...");
  });
  
  // progress OTA
  ArduinoOTA.onProgress([](unsigned int progress, unsigned int total) {
    int persentase = (progress / (total / 100));
    Serial.printf("Progress update: %d%%\r", persentase);
  });
  
  // OTA error
  ArduinoOTA.onError([](ota_error_t error) {
    Serial.printf("Error saat update: [%u] ", error);
    if (error == OTA_AUTH_ERROR) {
      Serial.println("Auth gagal");
    } else if (error == OTA_BEGIN_ERROR) {
      Serial.println("Begin gagal");
    } else if (error == OTA_CONNECT_ERROR) {
      Serial.println("Connect gagal");
    } else if (error == OTA_RECEIVE_ERROR) {
      Serial.println("Receive gagal");
    } else if (error == OTA_END_ERROR) {
      Serial.println("End gagal");
    }
  });
  
  Serial.println("OTA Update siap!");
  Serial.print("Hostname: esp32-sensor-suhu");
  Serial.print(" | IP: ");
  Serial.println(WiFi.localIP());
}

// SETUP AWAL
void setup() {
  Serial.begin(115200);
  delay(2000);
  
  Serial.println("========================================");
  Serial.println("   SISTEM MONITORING SUHU DENGAN OTA   ");
  Serial.println("========================================");
  Serial.println("Firmware Versi: 1.1.0");
  Serial.println("Interval Data: " + String(intervalPengiriman/1000) + " detik");
  Serial.println("----------------------------------------");
  
  // Mulai sensor suhu
  sensorSuhu.begin();
  
  // Sambung ke WiFi
  sambungkanKeWifi();
  
  // Setup OTA update
  setupOTA();
  
  // Cek apakah sensor terdeteksi
  int jumlahSensor = sensorSuhu.getDeviceCount();
  Serial.print("Sensor suhu terdeteksi: ");
  Serial.println(jumlahSensor);
  
  if (jumlahSensor > 0) {
    Serial.println("Sistem siap beroperasi");
  } else {
    Serial.println("Sensor tidak terdeteksi! Cek kabel.");
  }
  
  Serial.println("----------------------------------------");
}

// PROGRAM UTAMA
void loop() {
  // Handle OTA update
  ArduinoOTA.handle();
  
  unsigned long waktuSekarang = millis();
  
  // Kirim data sesuai interval yang ditentukan
  if (waktuSekarang - waktuKirimSebelumnya >= intervalPengiriman) {
    waktuKirimSebelumnya = waktuSekarang;
    
    // Baca suhu dari sensor
    sensorSuhu.requestTemperatures();
    float suhu = sensorSuhu.getTempCByIndex(0);
    
    // Cek apakah pembacaan suhu valid
    if (suhu != DEVICE_DISCONNECTED_C) {
      Serial.println("\n--- PEMBACAAN DATA ---");
      Serial.print("Suhu: ");
      Serial.print(suhu);
      Serial.println(" °C");
      Serial.print("Interval: ");
      Serial.print(intervalPengiriman/1000);
      Serial.println(" detik");
      
      // Kirim data ke kedua platform
      kirimKeThingspeak(suhu);
      kirimKeFirebase(suhu);
      
      Serial.println("Data berhasil dikirim!");
      Serial.println("Menunggu pembacaan berikutnya...");
      
    } else {
      Serial.println("Error: Gagal membaca sensor suhu");
    }
  }
  
  // Delay kecil untuk mengurangi beban CPU
  delay(1000);
}