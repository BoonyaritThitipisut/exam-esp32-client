#include "image_utils.h"

// BMP file header structure
#pragma pack(push, 1)
struct BMPHeader {
    uint16_t signature;      // 'BM'
    uint32_t fileSize;
    uint32_t reserved;
    uint32_t dataOffset;
    uint32_t headerSize;
    int32_t width;
    int32_t height;
    uint16_t planes;
    uint16_t bitsPerPixel;
    uint32_t compression;
    uint32_t imageSize;
    int32_t xPixelsPerMeter;
    int32_t yPixelsPerMeter;
    uint32_t colorsUsed;
    uint32_t colorsImportant;
};
#pragma pack(pop)

uint8_t* convertRGB565toRGB888(const lv_color_t* rgb565Buffer, int width, int height, size_t& outSize) {
    outSize = width * height * 3; // 3 bytes per pixel (RGB)
    uint8_t* rgb888 = (uint8_t*)malloc(outSize);
    
    if (!rgb888) {
        Serial.println("Failed to allocate RGB888 buffer");
        return nullptr;
    }
    
    for (int i = 0; i < width * height; i++) {
        lv_color_t color = rgb565Buffer[i];
        
        // Extract RGB components from RGB565
        // RGB565: RRRRR GGGGGG BBBBB
        uint8_t r = (color.ch.red << 3) | (color.ch.red >> 2);     // 5 bits -> 8 bits
        uint8_t g = (color.ch.green << 2) | (color.ch.green >> 4); // 6 bits -> 8 bits
        uint8_t b = (color.ch.blue << 3) | (color.ch.blue >> 2);   // 5 bits -> 8 bits
        
        rgb888[i * 3 + 0] = r;
        rgb888[i * 3 + 1] = g;
        rgb888[i * 3 + 2] = b;
    }
    
    return rgb888;
}

uint8_t* createBMPFromRGB888(const uint8_t* rgb888Data, int width, int height, size_t& outSize) {
    // Calculate row padding (BMP rows must be multiple of 4 bytes)
    int rowPadding = (4 - (width * 3) % 4) % 4;
    int rowSize = width * 3 + rowPadding;
    
    BMPHeader header;
    header.signature = 0x4D42; // 'BM'
    header.dataOffset = sizeof(BMPHeader);
    header.fileSize = header.dataOffset + (rowSize * height);
    header.reserved = 0;
    header.headerSize = 40; // BITMAPINFOHEADER size
    header.width = width;
    header.height = -height; // Negative height for top-down bitmap
    header.planes = 1;
    header.bitsPerPixel = 24;
    header.compression = 0; // BI_RGB (no compression)
    header.imageSize = rowSize * height;
    header.xPixelsPerMeter = 2835; // 72 DPI
    header.yPixelsPerMeter = 2835;
    header.colorsUsed = 0;
    header.colorsImportant = 0;
    
    outSize = header.fileSize;
    uint8_t* bmpData = (uint8_t*)malloc(outSize);
    
    if (!bmpData) {
        Serial.println("Failed to allocate BMP buffer");
        return nullptr;
    }
    
    // Copy header
    memcpy(bmpData, &header, sizeof(BMPHeader));
    
    // Copy pixel data with padding
    uint8_t* pixelData = bmpData + sizeof(BMPHeader);
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            int srcIdx = (y * width + x) * 3;
            int dstIdx = y * rowSize + x * 3;
            
            // BMP uses BGR order, so swap R and B
            pixelData[dstIdx + 0] = rgb888Data[srcIdx + 2]; // B
            pixelData[dstIdx + 1] = rgb888Data[srcIdx + 1]; // G
            pixelData[dstIdx + 2] = rgb888Data[srcIdx + 0]; // R
        }
        
        // Add padding bytes
        for (int p = 0; p < rowPadding; p++) {
            pixelData[y * rowSize + width * 3 + p] = 0;
        }
    }
    
    return bmpData;
}
