# API Endpoint สำหรับรับไฟล์ลายมือเขียน

## Endpoint
```
POST /api/exam/upload?question_id={questionId}
```

## Headers
```
Authorization: Bearer {token}
Content-Type: multipart/form-data; boundary=----WebKitFormBoundary7MA4YWxkTrZu0gW
```

## Request Body (Multipart Form Data)
```
------WebKitFormBoundary7MA4YWxkTrZu0gW
Content-Disposition: form-data; name="image"; filename="drawing.raw"
Content-Type: application/octet-stream

{binary BMP file data}
------WebKitFormBoundary7MA4YWxkTrZu0gW--
```

## ตัวอย่าง Implementation (Node.js + Express + Multer)

```javascript
const express = require('express');
const multer = require('multer');
const path = require('path');
const fs = require('fs');

const router = express.Router();

// Configure multer for file upload
const storage = multer.diskStorage({
  destination: function (req, file, cb) {
    const uploadDir = './uploads/handwriting';
    // Create directory if it doesn't exist
    if (!fs.existsSync(uploadDir)) {
      fs.mkdirSync(uploadDir, { recursive: true });
    }
    cb(null, uploadDir);
  },
  filename: function (req, file, cb) {
    const questionId = req.query.question_id;
    const userId = req.user.id; // From auth middleware
    const timestamp = Date.now();
    const ext = path.extname(file.originalname) || '.bmp';
    cb(null, `user_${userId}_q_${questionId}_${timestamp}${ext}`);
  }
});

const upload = multer({
  storage: storage,
  limits: {
    fileSize: 5 * 1024 * 1024 // 5MB max
  },
  fileFilter: function (req, file, cb) {
    // Accept images only
    if (!file.mimetype.startsWith('image/') && 
        !file.mimetype.includes('octet-stream')) {
      return cb(new Error('Only image files are allowed!'), false);
    }
    cb(null, true);
  }
});

// Upload endpoint
router.post('/exam/upload', 
  authenticateToken, // Your auth middleware
  upload.single('image'), 
  async (req, res) => {
    try {
      const questionId = parseInt(req.query.question_id);
      const userId = req.user.id;

      if (!questionId) {
        return res.status(400).json({
          ok: false,
          error: 'question_id is required'
        });
      }

      if (!req.file) {
        return res.status(400).json({
          ok: false,
          error: 'No file uploaded'
        });
      }

      // Save to database
      const answer = await ExamAnswer.findOne({
        where: {
          user_id: userId,
          question_id: questionId,
          exam_session_id: req.user.currentExamSessionId // From session
        }
      });

      if (answer) {
        // Update existing answer
        answer.handwriting_image_path = req.file.path;
        answer.handwriting_image_url = `/uploads/handwriting/${req.file.filename}`;
        await answer.save();
      } else {
        // Create new answer
        await ExamAnswer.create({
          user_id: userId,
          question_id: questionId,
          exam_session_id: req.user.currentExamSessionId,
          handwriting_image_path: req.file.path,
          handwriting_image_url: `/uploads/handwriting/${req.file.filename}`
        });
      }

      res.json({
        ok: true,
        message: 'Handwriting uploaded successfully',
        file: {
          filename: req.file.filename,
          size: req.file.size,
          path: req.file.path
        }
      });

    } catch (error) {
      console.error('Upload error:', error);
      res.status(500).json({
        ok: false,
        error: 'Failed to upload handwriting'
      });
    }
  }
);

module.exports = router;
```

## ตัวอย่าง Database Schema

```javascript
// ExamAnswer model
const ExamAnswer = sequelize.define('ExamAnswer', {
  id: {
    type: DataTypes.INTEGER,
    primaryKey: true,
    autoIncrement: true
  },
  user_id: {
    type: DataTypes.INTEGER,
    allowNull: false
  },
  question_id: {
    type: DataTypes.INTEGER,
    allowNull: false
  },
  exam_session_id: {
    type: DataTypes.INTEGER,
    allowNull: false
  },
  // For multiple choice questions
  selected_choice_ids: {
    type: DataTypes.JSON,
    defaultValue: []
  },
  // For handwriting questions
  handwriting_image_path: {
    type: DataTypes.STRING,
    allowNull: true
  },
  handwriting_image_url: {
    type: DataTypes.STRING,
    allowNull: true
  },
  created_at: {
    type: DataTypes.DATE,
    defaultValue: DataTypes.NOW
  },
  updated_at: {
    type: DataTypes.DATE,
    defaultValue: DataTypes.NOW
  }
});
```

## Response Format

### Success Response
```json
{
  "ok": true,
  "message": "Handwriting uploaded successfully",
  "file": {
    "filename": "user_1_q_5_1706425200000.bmp",
    "size": 168054,
    "path": "./uploads/handwriting/user_1_q_5_1706425200000.bmp"
  }
}
```

### Error Response
```json
{
  "ok": false,
  "error": "No file uploaded"
}
```

## การทดสอบด้วย curl

```bash
curl -X POST \
  'http://localhost:3000/api/exam/upload?question_id=5' \
  -H 'Authorization: Bearer YOUR_TOKEN' \
  -F 'image=@/path/to/test.bmp'
```

## การทดสอบด้วย Postman

1. Method: POST
2. URL: `http://localhost:3000/api/exam/upload?question_id=5`
3. Headers:
   - Authorization: Bearer {your_token}
4. Body:
   - Type: form-data
   - Key: image (type: File)
   - Value: Select a BMP file

## ข้อควรระวัง

1. **File Size Limit**: ตั้งค่า limit ให้เหมาะสม (แนะนำ 5MB)
2. **File Type Validation**: ตรวจสอบ MIME type
3. **Storage**: ใช้ cloud storage (S3, GCS) สำหรับ production
4. **Security**: ตรวจสอบ authentication และ authorization
5. **Cleanup**: ลบไฟล์เก่าที่ไม่ใช้แล้ว
6. **Image Processing**: อาจต้องแปลง BMP เป็น PNG/JPEG เพื่อประหยัดพื้นที่

## การแปลง BMP เป็น PNG (Optional)

```javascript
const sharp = require('sharp');

// After file upload
const pngPath = req.file.path.replace('.bmp', '.png');
await sharp(req.file.path)
  .png({ quality: 80 })
  .toFile(pngPath);

// Delete original BMP
fs.unlinkSync(req.file.path);

// Update database with PNG path
answer.handwriting_image_path = pngPath;
```
