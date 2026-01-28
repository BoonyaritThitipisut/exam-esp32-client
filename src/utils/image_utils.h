#ifndef IMAGE_UTILS_H
#define IMAGE_UTILS_H

#include <Arduino.h>
#include <lvgl.h>

// Convert RGB565 buffer to RGB888 (24-bit)
// Returns allocated buffer that must be freed by caller
uint8_t* convertRGB565toRGB888(const lv_color_t* rgb565Buffer, int width, int height, size_t& outSize);

// Create a simple BMP file from RGB888 data
// Returns allocated buffer that must be freed by caller
uint8_t* createBMPFromRGB888(const uint8_t* rgb888Data, int width, int height, size_t& outSize);

#endif // IMAGE_UTILS_H
