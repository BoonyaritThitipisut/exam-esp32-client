# ESP32 Exam Client

LVGL-based exam application for ESP32 with touchscreen display.

## Hardware Requirements
- ESP32 (ESP32-S3 recommended for better performance)
- TFT Display with touch (e.g., ILI9341, ST7789)
- Recommended: 320x240 or 480x320 resolution
- WiFi connectivity

## Features
- ✅ Student login with JWT authentication
- ✅ View available exams (filtered by time)
- ✅ Take exam with randomized questions and choices
- ✅ Multiple choice questions (MCQ & Multi-select)
- ✅ Handwriting/drawing input for essay questions
- ✅ Real-time countdown timer
- ✅ Auto-submit on timeout
- ✅ Responsive UI that adapts to screen size

## Setup

### 1. Install PlatformIO
```bash
# Install PlatformIO CLI or use VS Code extension
pip install platformio
```

### 2. Configure WiFi and API
Edit `src/config/wifi_config.h`:
```cpp
#define WIFI_SSID "your-wifi-name"
#define WIFI_PASSWORD "your-wifi-password"
#define API_BASE_URL "http://192.168.1.100:3000/api"
```

### 3. Build and Upload
```bash
pio run -t upload
```

## API Endpoints Used
- `POST /api/auth/login` - Student login
- `GET /api/exam/status` - Check exam session status
- `POST /api/exam/start` - Start exam
- `GET /api/exam/questions` - Get all questions
- `POST /api/exam/answer` - Submit answer
- `POST /api/exam/submit` - Submit exam

## Screen Flow
1. **Login Screen** → Enter student ID and password
2. **Exam List Screen** → Select available exam
3. **Question Screen** → Answer questions one by one
4. **Result Screen** → Show completion message

## Memory Optimization
- Questions loaded in batches if needed
- Images compressed and cached
- Minimal JSON parsing overhead
- Efficient LVGL widget reuse

## License
MIT
