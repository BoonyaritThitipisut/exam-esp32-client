#ifndef CANVAS_WIDGET_H
#define CANVAS_WIDGET_H

#include <lvgl.h>

// Initialize a canvas for drawing
// width/height: dimensions of the drawing area
lv_obj_t* create_drawing_canvas(lv_obj_t* parent, int width, int height);

// Clear the canvas
void clear_canvas(lv_obj_t* canvas);

// Get the canvas buffer (RGB565)
lv_color_t* get_canvas_buffer(lv_obj_t* canvas);

#endif // CANVAS_WIDGET_H
