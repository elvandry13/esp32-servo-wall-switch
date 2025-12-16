# ESP32 Servo Wall Switch IoT

Project ini adalah **sistem IoT berbasis ESP32** untuk mengontrol **sakelar lampu dinding (wall switch)** menggunakan **motor servo**, yang dikendalikan melalui **Telegram Bot**. Sistem ini dirancang agar **tanpa mengubah instalasi listrik**, karena servo menekan sakelar secara mekanik.

Project ini cocok untuk:
- 🔧 Smart Home DIY
- 🎓 Media pembelajaran IoT / Embedded (SMK / Mahasiswa)
- 🏠 Retrofit rumah lama tanpa ubah kabel

---

## ✨ Fitur Utama

- ✅ Kontrol lampu **ON / OFF via Telegram Bot**
- ✅ **Motor servo** menekan sakelar dinding secara mekanik
- ✅ **Kalibrasi sudut servo via Serial Monitor** (real-time)
- ✅ Konfigurasi **WiFi SSID & Password via Serial**
- ✅ Penyimpanan konfigurasi menggunakan **Preferences (NVS ESP32)**
- ✅ Proteksi akses Telegram menggunakan **Admin Chat ID**
- ✅ Struktur kode modular & mudah dikembangkan

---

## 🧰 Hardware yang Dibutuhkan

- ESP32 Dev Module
- Motor Servo (SG90 / MG90 / sejenis)
- Catu daya servo (disarankan terpisah dari ESP32)
- Bracket / mekanik penekan sakelar (3D print / custom)
- Kabel jumper

---

## 📚 Library yang Digunakan

- `WiFi.h`
- `WiFiClientSecure.h`
- `UniversalTelegramBot`
- `ArduinoJson`
- `Preferences`
- `ESP32Servo`

Pastikan semua library sudah terinstall di Arduino IDE.

---

## ⚙️ Cara Kerja Singkat

1. ESP32 terhubung ke WiFi
2. ESP32 login ke Telegram Bot
3. User mengirim perintah melalui Telegram:
   - `/on`  → Servo menekan sakelar (lampu nyala)
   - `/off` → Servo menekan sakelar (lampu mati)
4. Sudut servo dan WiFi dapat dikonfigurasi melalui **Serial Monitor**
5. Semua konfigurasi disimpan di **memory internal ESP32 (NVS)**

---

## 🖥️ Perintah Telegram

| Command | Fungsi |
|------|------|
| `/start` | Menampilkan daftar perintah |
| `/on` | Menyalakan lampu |
| `/off` | Mematikan lampu |
| `/status` | Menampilkan status lampu |

---

## 🔧 Konfigurasi via Serial Monitor

Gunakan **baudrate 115200** dan kirim perintah berikut:

### Set Sudut Servo
```
SET_ON 45
SET_OFF 120
```

### Test Sudut Servo (Real-Time Calibration)
```
TEST 90
```
Servo akan langsung bergerak sesuai dengan sudut yang diinputkan.

### Set WiFi
```
SET_WIFI NamaWifi
SET_PASS PasswordWifi
```

### Simpan Konfigurasi
```
SAVE
```
ESP32 akan restart dan menggunakan konfigurasi baru.

### Cek Status
```
STATUS
```

---

## 🔐 Keamanan Credential

Project ini menggunakan file terpisah:
```
credentials.h
```

**Jangan upload file ini ke GitHub.**
Tambahkan ke `.gitignore`:
```
credentials.h
```

### Contoh `credentials_example.h`
```cpp
#define BOT_TOKEN "YOUR_BOT_TOKEN"
#define ADMIN_CHAT_ID "YOUR_CHAT_ID"
#define WIFI_SSID ""
#define WIFI_PASS ""
```

---

## 🚀 Instalasi & Upload

1. Clone repository ini
2. Buat file `credentials.h`
3. Isi nama wifi SSID, wifi password, token bot & chat ID
4. Upload sketch ke ESP32
5. Buka Serial Monitor untuk konfigurasi awal

---

## 📄 Lisensi

Project ini bersifat **open-source** dan bebas digunakan untuk pembelajaran dan pengembangan pribadi.

---

## 🙌 Kontributor

Dikembangkan untuk project IoT & pembelajaran embedded systems berbasis ESP32.

Jika project ini bermanfaat, jangan lupa ⭐ repository ini.

