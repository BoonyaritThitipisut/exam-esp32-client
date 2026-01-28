#include <Arduino.h>
#include <lvgl.h>
#include <TFT_eSPI.h>
#include "config/wifi_config.h"
#include "api/api_client.h"
#include "api/auth_api.h"
#include "api/exam_api.h"
#include "ui/ui_manager.h"

// Display and touch
TFT_eSPI tft = TFT_eSPI();

// LVGL display buffer
static const uint16_t screenWidth = 480;
static const uint16_t screenHeight = 320;
static lv_disp_draw_buf_t draw_buf;
static lv_color_t buf[screenWidth * 10];

// API clients
APIClient* apiClient;
AuthAPI* authAPI;
ExamAPI* examAPI;
UIManager* uiManager;

// Display flushing
void my_disp_flush(lv_disp_drv_t *disp, const lv_area_t *area, lv_color_t *color_p) {
    uint32_t w = (area->x2 - area->x1 + 1);
    uint32_t h = (area->y2 - area->y1 + 1);

    tft.startWrite();
    tft.setAddrWindow(area->x1, area->y1, w, h);
    tft.pushColors((uint16_t *)&color_p->full, w * h, true);
    tft.endWrite();

    lv_disp_flush_ready(disp);
}

// Touch reading (if using touch screen)
void my_touchpad_read(lv_indev_drv_t *indev_driver, lv_indev_data_t *data) {
    uint16_t touchX, touchY;
    bool touched = tft.getTouch(&touchX, &touchY);

    if (touched) {
        data->state = LV_INDEV_STATE_PR;
        data->point.x = touchX;
        data->point.y = touchY;
    } else {
        data->state = LV_INDEV_STATE_REL;
    }
}

void setup() {
    Serial.begin(115200);
    Serial.println("ESP32 Exam Client Starting...");

    // Initialize display
    tft.begin();
    tft.setRotation(1); // Landscape
    tft.fillScreen(TFT_BLACK);
    
    // Initialize touch calibration (adjust these values for your display)
    uint16_t calData[5] = {275, 3620, 264, 3532, 1};
    tft.setTouch(calData);

    // Initialize LVGL
    lv_init();

    // Initialize display buffer
    lv_disp_draw_buf_init(&draw_buf, buf, NULL, screenWidth * 10);

    // Initialize display driver
    static lv_disp_drv_t disp_drv;
    lv_disp_drv_init(&disp_drv);
    disp_drv.hor_res = screenWidth;
    disp_drv.ver_res = screenHeight;
    disp_drv.flush_cb = my_disp_flush;
    disp_drv.draw_buf = &draw_buf;
    lv_disp_drv_register(&disp_drv);

    // Initialize touch driver
    static lv_indev_drv_t indev_drv;
    lv_indev_drv_init(&indev_drv);
    indev_drv.type = LV_INDEV_TYPE_POINTER;
    indev_drv.read_cb = my_touchpad_read;
    lv_indev_drv_register(&indev_drv);

    // Initialize API clients
    apiClient = new APIClient();
    authAPI = new AuthAPI(apiClient);
    examAPI = new ExamAPI(apiClient);

    // Connect to WiFi
    Serial.println("Connecting to WiFi...");
    if (!apiClient->connectWiFi()) {
        Serial.println("WiFi connection failed!");
        // Show error on screen
        lv_obj_t* label = lv_label_create(lv_scr_act());
        lv_label_set_text(label, "WiFi Connection Failed!\nCheck config/wifi_config.h");
        lv_obj_center(label);
        return;
    }

    // Initialize UI
    uiManager = new UIManager(apiClient, authAPI, examAPI);
    uiManager->init();

    Serial.println("Setup complete!");
}

void loop() {
    lv_timer_handler(); // Handle LVGL tasks
    delay(5); // Small delay to prevent watchdog issues
}
