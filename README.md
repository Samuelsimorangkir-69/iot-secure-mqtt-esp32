# IoT Secure MQTT — ESP32

Proyek monitoring sensor **DHT** (suhu & kelembaban) dan **LDR** (cahaya) berbasis **ESP32** yang mengamankan komunikasi MQTT menggunakan **broker privat Mosquitto** dengan autentikasi `username` dan `password`.

## Fitur Keamanan
- **Broker Privat Mosquitto**: Menggunakan port `1883` (ESP32) dan WebSocket port `9001` (dashboard web).
- **Autentikasi Wajib**: `allow_anonymous false` dengan `password_file` sehingga klien tanpa kredensial yang sah ditolak.
- **Pemisahan Kredensial**: Kredensial WiFi dan MQTT disimpan di `include/secrets.h` (diabaikan oleh `.gitignore` agar tidak ter-commit ke GitHub).

## Struktur Proyek
- `src/main.cpp` — Kode utama ESP32 untuk membaca sensor dan mengirim data ke topik `iot/parkir/#`.
- `include/secrets.h` — Berkas kredensial WiFi & MQTT (tidak di-commit ke GitHub).
- `web/index.html` — Dashboard monitoring web via MQTT WebSocket (port `9001`).
- `platformio.ini` — Konfigurasi PlatformIO (`esp32dev`, `PubSubClient`, `DHT sensor library`).

## Cara Menjalankan

### 1. Setup Broker Privat (Mosquitto)
Buat berkas `mosquitto.conf`:
```conf
listener 1883
listener 9001
protocol websockets
allow_anonymous false
password_file passwd
```
Buat user dan jalankan broker:
```bash
mosquitto_passwd -c passwd user1
mosquitto -c mosquitto.conf -v
```

### 2. Konfigurasi & Upload ESP32
1. Pastikan `include/secrets.h` berisi SSID WiFi, password WiFi, IP broker, `MQTT_USER`, dan `MQTT_PASS`.
2. Build dan upload firmware menggunakan **PlatformIO** (`esp32dev`, baud rate `115200`).

### 3. Dashboard Web
Buka `web/index.html` di browser, masukkan **IP Broker**, **Port WebSocket (`9001`)**, **Username**, dan **Password**, lalu klik **Hubungkan**.

## Uji "Serang lalu Amankan"
```bash
# Tanpa kredensial -> DITOLAK
mosquitto_sub -h <IP_BROKER> -t "iot/parkir/#" -v

# Dengan kredensial -> BERHASIL
mosquitto_sub -h <IP_BROKER> -u user1 -P <PASSWORD> -t "iot/parkir/#" -v
```
