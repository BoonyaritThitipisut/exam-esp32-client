#include "canvas_widget.h"
#include <vector>

static lv_point_t last_point = {-1, -1};
static bool is_drawing = false;

static void canvas_event_cb(lv_event_t* e) {
    lv_event_code_t code = lv_event_get_code(e);
    lv_obj_t* canvas = lv_event_get_target(e);
    
    if (code == LV_EVENT_PRESSING) {
        lv_indev_t* indev = lv_indev_get_act();
        if (indev) {
            lv_point_t point;
            lv_indev_get_point(indev, &point);
            
            // Transform point to canvas relative coordinates
            lv_area_t scale;
            lv_obj_get_coords(canvas, &scale);
            
            point.x -= scale.x1;
            point.y -= scale.y1;
            
            // Draw line from last point
            if (last_point.x != -1) {
                 lv_draw_line_dsc_t line_dsc;
                 lv_draw_line_dsc_init(&line_dsc);
                 line_dsc.color = lv_color_black();
                 line_dsc.width = 2;
                 line_dsc.round_end = 1;
                 line_dsc.round_start = 1;
                 
                 // LVGL 8.3 canvas drawing needs layer buffer manipulation or simpler calls
                 // standard lv_canvas_draw_line works locally
                 lv_point_t points[2];
                 points[0] = last_point;
                 points[1] = point;
                 
                 lv_canvas_draw_line(canvas, points, 2, &line_dsc);
            }
            last_point = point;
            is_drawing = true;
        }
    } else if (code == LV_EVENT_RELEASED) {
        last_point.x = -1;
        last_point.y = -1;
        is_drawing = false;
    } else if (code == LV_EVENT_PRESSED) {
        lv_indev_t* indev = lv_indev_get_act();
        if (indev) {
            lv_point_t point;
            lv_indev_get_point(indev, &point);
             
            lv_area_t scale;
            lv_obj_get_coords(canvas, &scale);
            point.x -= scale.x1;
            point.y -= scale.y1;
            
            last_point = point;
        }
    }
}

lv_obj_t* create_drawing_canvas(lv_obj_t* parent, int width, int height) {
    // Allocate buffer for canvas (width * height * 2 bytes for RGB565)
    // IMPORTANT: This buffer usually needs to be static or heap allocated and persist
    // Since we destroy/create screens, we should better manage this. 
    // For simplicity in this demo, we'll alloc on heap and user must attach event to free it on delete??
    // Or just use a big enough static buffer if size is fixed.
    // Let's use heap.
    
    lv_color_t* cbuf = (lv_color_t*)malloc(LV_CANVAS_BUF_SIZE_TRUE_COLOR(width, height));
    // Fill with white
    for(int i=0; i < width * height; i++) {
        cbuf[i] = lv_color_white(); 
    }

    lv_obj_t * canvas = lv_canvas_create(parent);
    lv_canvas_set_buffer(canvas, cbuf, width, height, LV_IMG_CF_TRUE_COLOR);
    lv_obj_set_size(canvas, width, height);
    lv_obj_add_event_cb(canvas, canvas_event_cb, LV_EVENT_ALL, NULL);
    lv_obj_add_flag(canvas, LV_OBJ_FLAG_CLICKABLE);
    
    // Add cleanup callback
    lv_obj_add_event_cb(canvas, [](lv_event_t* e){
        if(lv_event_get_code(e) == LV_EVENT_DELETE) {
            lv_obj_t* obj = lv_event_get_target(e);
            lv_img_dsc_t* img = lv_canvas_get_img(obj);
            if(img && img->data) {
                free((void*)img->data);
            }
        }
    }, LV_EVENT_DELETE, NULL);

    return canvas;
}

void clear_canvas(lv_obj_t* canvas) {
    lv_canvas_fill_bg(canvas, lv_color_white(), LV_OPA_COVER);
}

lv_color_t* get_canvas_buffer(lv_obj_t* canvas) {
    lv_img_dsc_t* img = lv_canvas_get_img(canvas);
    if (img && img->data) {
        return (lv_color_t*)img->data;
    }
    return nullptr;
}
