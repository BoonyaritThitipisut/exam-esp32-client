# การอัปเดตระบบอัปโหลดลายมือเขียน (Handwriting Upload System)

## สรุปการเปลี่ยนแปลง

### 1. ✅ เพิ่มฟังก์ชัน `get_canvas_buffer` ใน `canvas_widget.cpp`
- **ไฟล์**: `src/ui/widgets/canvas_widget.cpp`
- **การเปลี่ยนแปลง**: เพิ่มฟังก์ชันสำหรับดึง buffer จาก canvas object
- **วัตถุประสงค์**: ใช้สำหรับเข้าถึงข้อมูลรูปภาพที่วาดบน canvas

### 2. ✅ อัปเดตฟังก์ชัน `postMultipart` ใน `api_client.cpp`
- **ไฟล์**: `src/api/api_client.cpp`
- **การเปลี่ยนแปลง**: 
  - สร้าง boundary สำหรับ multipart/form-data
  - สร้าง header และ footer ตามมาตรฐาน HTTP multipart
  - รวม header + image data + footer เป็น buffer เดียว
  - ตั้ง Content-Type header ให้ถูกต้อง
  - เพิ่ม timeout เป็น 3 เท่าสำหรับการอัปโหลดไฟล์
- **วัตถุประสงค์**: ส่งไฟล์แบบ multipart/form-data ที่ถูกต้องตามมาตรฐาน

### 3. ✅ สร้าง Image Conversion Utilities
- **ไฟล์ใหม่**: 
  - `src/utils/image_utils.h`
  - `src/utils/image_utils.cpp`
- **ฟังก์ชัน**:
  - `convertRGB565toRGB888()`: แปลง RGB565 (16-bit) เป็น RGB888 (24-bit)
  - `createBMPFromRGB888()`: สร้างไฟล์ BMP จาก RGB888 data
- **วัตถุประสงค์**: แปลง canvas buffer เป็นรูปแบบ BMP ที่เซิร์ฟเวอร์สามารถอ่านได้

### 4. ✅ Implement ฟังก์ชัน `uploadHandwriting` ใน `exam_api.cpp`
- **ไฟล์**: `src/api/exam_api.cpp`
- **การเปลี่ยนแปลง**:
  - ตรวจสอบความถูกต้องของข้อมูลรูปภาพ
  - สร้าง endpoint พร้อม question_id parameter
  - เรียกใช้ `postMultipart` เพื่ออัปโหลด
  - จัดการ response และ error handling
  - เพิ่ม logging สำหรับ debugging
- **วัตถุประสงค์**: อัปโหลดรูปภาพลายมือเขียนไปยัง API

### 5. ✅ อัปเดต `question_screen.cpp` ให้ใช้ image conversion
- **ไฟล์**: `src/ui/screens/question_screen.cpp`
- **การเปลี่ยนแปลง**:
  - Include `image_utils.h`
  - แปลง RGB565 canvas buffer เป็น RGB888
  - สร้างไฟล์ BMP จาก RGB888 data
  - อัปโหลด BMP file แทน raw buffer
  - จัดการ memory ให้ถูกต้อง (free allocated buffers)
  - เพิ่ม error handling และ logging
- **วัตถุประสงค์**: ส่งรูปภาพในรูปแบบมาตรฐานที่เซิร์ฟเวอร์รองรับ

## การทำงานของระบบ

### Flow การอัปโหลดลายมือเขียน:

1. **ผู้ใช้วาดบน Canvas** → LVGL canvas widget (RGB565 format)
2. **กดปุ่ม Next/Submit** → `nextButtonCallback()` ถูกเรียก
3. **ดึงข้อมูลจาก Canvas** → `lv_canvas_get_img()` ได้ RGB565 buffer
4. **แปลงเป็น RGB888** → `convertRGB565toRGB888()`
5. **สร้างไฟล์ BMP** → `createBMPFromRGB888()`
6. **อัปโหลดผ่าน API** → `uploadHandwriting()` → `postMultipart()`
7. **ส่งไปยังเซิร์ฟเวอร์** → HTTP POST with multipart/form-data
8. **รับ Response** → ตรวจสอบความสำเร็จและ mark question as answered

## รายละเอียดทางเทคนิค

### RGB565 → RGB888 Conversion
- RGB565: 5 bits Red, 6 bits Green, 5 bits Blue (16-bit total)
- RGB888: 8 bits Red, 8 bits Green, 8 bits Blue (24-bit total)
- การแปลง: ขยาย bits โดยการ shift และ OR กับ bits สูงสุด

### BMP File Format
- Header: 54 bytes (BITMAPFILEHEADER + BITMAPINFOHEADER)
- Pixel Data: BGR order (not RGB)
- Row Padding: แต่ละแถวต้องเป็นทวีคูณของ 4 bytes
- Height: ใช้ค่าลบเพื่อให้เป็น top-down bitmap

### Multipart Form Data Format
```
--{boundary}
Content-Disposition: form-data; name="image"; filename="drawing.raw"
Content-Type: application/octet-stream

{binary image data}
--{boundary}--
```

## Memory Management
- ทุกครั้งที่ allocate memory ด้วย `malloc()` จะมีการ `free()` เสมอ
- Canvas buffer ถูก free อัตโนมัติเมื่อ canvas object ถูก delete
- Temporary buffers (RGB888, BMP) ถูก free หลังการอัปโหลด

## Error Handling
- ตรวจสอบ null pointers ก่อนใช้งาน
- ตรวจสอบ memory allocation success
- ตรวจสอบ HTTP response status
- แสดง error messages ผ่าน Serial monitor

## การทดสอบที่แนะนำ
1. ทดสอบวาดรูปบน canvas และอัปโหลด
2. ตรวจสอบ Serial monitor สำหรับ debug messages
3. ตรวจสอบขนาดไฟล์ที่อัปโหลด (ควรเป็น BMP file ที่ถูกต้อง)
4. ตรวจสอบ memory usage (ระวัง heap overflow บน ESP32)
5. ทดสอบกรณี error (network failure, server error, etc.)

## ข้อควรระวัง
- Canvas ขนาดใหญ่จะใช้ RAM มาก (280x200 pixels = ~110KB for RGB565)
- การแปลงเป็น BMP จะใช้ memory เพิ่มขึ้นชั่วคราว (~168KB for RGB888 + BMP)
- ESP32 มี heap จำกัด ควรระวังเรื่อง memory fragmentation
- Timeout สำหรับ upload ตั้งไว้ 30 วินาที (API_TIMEOUT * 3)

## Next Steps (ถ้าต้องการปรับปรุงเพิ่มเติม)
1. เพิ่มการบีบอัดรูปภาพ (JPEG compression) เพื่อลดขนาดไฟล์
2. เพิ่ม progress indicator ระหว่างอัปโหลด
3. เพิ่ม retry mechanism กรณีอัปโหลดล้มเหลว
4. Cache รูปภาพไว้ local กรณี network ขัดข้อง
5. เพิ่มการ validate รูปภาพก่อนอัปโหลด (ตรวจสอบว่าวาดแล้วหรือยัง)
