# ESP32 Exam Client - Setup Guide

## 📋 สิ่งที่ต้องเตรียม

### Hardware
- ESP32 (แนะนำ ESP32-S3 สำหรับ performance ที่ดีกว่า)
- TFT Display พร้อม Touch (เช่น ILI9341, ST7789, ST7796)
- ขนาดจอแนะนำ: 320x240 หรือ 480x320 pixels
- microSD card (optional - สำหรับเก็บ cache)

### Software
- PlatformIO (VS Code Extension หรือ CLI)
- Arduino Framework
- Libraries (จะติดตั้งอัตโนมัติผ่าน platformio.ini):
  - LVGL 8.3
  - TFT_eSPI
  - ArduinoJson

## 🔧 การติดตั้ง

### 1. ติดตั้ง PlatformIO
```bash
# ถ้าใช้ VS Code ให้ติดตั้ง PlatformIO IDE Extension
# หรือติดตั้งผ่าน pip
pip install platformio
```

### 2. Config WiFi และ API
แก้ไขไฟล์ `src/config/wifi_config.h`:
```cpp
#define WIFI_SSID "ชื่อ-WiFi-ของคุณ"
#define WIFI_PASSWORD "รหัสผ่าน-WiFi"
#define API_BASE_URL "http://192.168.1.100:3000/api"  // เปลี่ยนเป็น IP ของ server
```

### 3. Config จอแสดงผล
แก้ไขไฟล์ `.pio/libdeps/esp32dev/TFT_eSPI/User_Setup.h` หรือสร้าง `User_Setup.h` ของคุณเอง:

**สำหรับ ILI9341 (320x240):**
```cpp
#define ILI9341_DRIVER
#define TFT_WIDTH  240
#define TFT_HEIGHT 320

// Pins (ปรับตามการต่อของคุณ)
#define TFT_MISO 19
#define TFT_MOSI 23
#define TFT_SCLK 18
#define TFT_CS   15
#define TFT_DC    2
#define TFT_RST   4

// Touch pins
#define TOUCH_CS 21
```

**สำหรับ ST7796 (480x320):**
```cpp
#define ST7796_DRIVER
#define TFT_WIDTH  320
#define TFT_HEIGHT 480

// Pins
#define TFT_MISO 19
#define TFT_MOSI 23
#define TFT_SCLK 18
#define TFT_CS   15
#define TFT_DC    2
#define TFT_RST   4
```

### 4. Build และ Upload
```bash
# Build project
pio run

# Upload to ESP32
pio run -t upload

# Monitor serial output
pio device monitor
```

## 📱 การใช้งาน

### 1. Login
- เปิดเครื่อง ESP32
- รอจนเชื่อมต่อ WiFi สำเร็จ
- กรอก Student ID และ Password
- กด Login

### 2. เลือกข้อสอบ
- ระบบจะแสดงข้อสอบที่เปิดให้ทำในเวลานั้น
- เลือกข้อสอบที่ต้องการทำ

### 3. ทำข้อสอบ
- คำถามจะแสดงทีละข้อ (full screen)
- เลือกคำตอบ (checkbox สำหรับ MCQ) หรือวาดรูป (สำหรับข้อเขียน)
- กด "Next" เพื่อไปข้อถัดไป
- กด "Previous" เพื่อกลับไปแก้ไขข้อก่อนหน้า
- มี Timer แสดงเวลาที่เหลือด้านบนขวา
- ข้อสุดท้ายจะมีปุ่ม "Submit" ซึ่งจะส่งข้อสอบและคะแนนทันที

### 4. ส่งข้อสอบ
- กดปุ่ม "Submit" เมื่อทำเสร็จ
- หรือระบบจะส่งอัตโนมัติเมื่อหมดเวลา
- แสดงหน้า "Exam Submitted!" เมื่อส่งสำเร็จ
- กด "Back to List" เพื่อกลับไปหน้ารายการสอบ

## 🎨 Features

### ✅ ที่ทำเสร็จแล้ว
- Login screen พร้อม authentication และ Loading state
- Exam List screen แสดงรายการสอบจริงจาก API
- Question screen พร้อมระบบนำทาง (Next/Previous)
- รองรับ MCQ และ Multi-select MCQ
- รองรับ Handwriting/Drawing input สำหรับข้อเขียน
- Timer แสดงเวลาที่เหลือ
- Auto-submit เมื่อหมดเวลา
- Randomized questions (สุ่มลำดับคำถาม)
- Responsive UI (ปรับตามขนาดจอ)

### 🚧 ที่ยังทำไม่เสร็จ
- Local caching (Offline mode บางส่วน)
- Image compression สำหรับ Handwriting (ตอนนี้ส่ง Raw/RGB)

## 🐛 Troubleshooting

### จอไม่แสดงผล
- ตรวจสอบ pins ใน User_Setup.h
- ตรวจสอบ driver ของจอ (ILI9341, ST7789, etc.)
- ลอง reset ESP32

### WiFi เชื่อมต่อไม่ได้
- ตรวจสอบ SSID และ Password
- ตรวจสอบว่า ESP32 อยู่ในระยะของ WiFi
- ดู Serial Monitor สำหรับ error messages

### Touch ไม่ทำงาน
- Calibrate touch screen (ปรับค่า calData[] ใน main.cpp)
- ตรวจสอบ TOUCH_CS pin

### API ไม่ตอบกลับ
- ตรวจสอบว่า server ทำงานอยู่
- ตรวจสอบ API_BASE_URL ใน wifi_config.h
- ตรวจสอบว่า ESP32 และ server อยู่ใน network เดียวกัน

## 📊 Memory Usage

- LVGL: ~50KB RAM
- Display buffer: ~10KB
- JSON parsing: ~16KB (สำหรับ questions)
- Total: ~80KB (ESP32 มี 520KB RAM)

## 🔐 Security Notes

- JWT token เก็บใน RAM (หายเมื่อปิดเครื่อง)
- ไม่มีการเก็บ password
- ควรใช้ HTTPS สำหรับ production (ต้อง config SSL)

## 📝 License
MIT
