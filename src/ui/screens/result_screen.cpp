#include "result_screen.h"
#include "../ui_manager.h"

static void homeButtonCallback(lv_event_t* e) {
    lv_event_code_t code = lv_event_get_code(e);
    if (code == LV_EVENT_CLICKED) {
        UIManager* uiManager = (UIManager*)lv_event_get_user_data(e);
        uiManager->showExamListScreen();
    }
}

lv_obj_t* createResultScreen(UIManager* uiManager) {
    lv_obj_t* screen = lv_obj_create(NULL);
    lv_obj_set_style_bg_color(screen, lv_color_hex(0xF0F0F0), 0);
    
    // Container
    lv_obj_t* container = lv_obj_create(screen);
    lv_obj_set_size(container, LV_PCT(80), LV_SIZE_CONTENT);
    lv_obj_center(container);
    lv_obj_set_flex_flow(container, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_flex_align(container, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_all(container, 40, 0);
    
    // Success icon (checkmark)
    lv_obj_t* icon = lv_label_create(container);
    lv_label_set_text(icon, LV_SYMBOL_OK);
    lv_obj_set_style_text_font(icon, &lv_font_montserrat_48, 0);
    lv_obj_set_style_text_color(icon, lv_color_hex(0x4CAF50), 0);
    
    // Title
    lv_obj_t* title = lv_label_create(container);
    lv_label_set_text(title, "Exam Submitted!");
    lv_obj_set_style_text_font(title, &lv_font_montserrat_32, 0);
    lv_obj_set_style_text_color(title, lv_color_hex(0x333333), 0);
    lv_obj_set_style_pad_top(title, 20, 0);
    
    // Message
    lv_obj_t* message = lv_label_create(container);
    lv_label_set_text(message, "Your exam has been submitted successfully.\nThank you!");
    lv_label_set_long_mode(message, LV_LABEL_LONG_WRAP);
    lv_obj_set_width(message, LV_PCT(100));
    lv_obj_set_style_text_align(message, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_set_style_text_font(message, &lv_font_montserrat_18, 0);
    lv_obj_set_style_text_color(message, lv_color_hex(0x666666), 0);
    lv_obj_set_style_pad_top(message, 20, 0);
    
    // Home Button
    lv_obj_t* homeBtn = lv_btn_create(container);
    lv_obj_set_width(homeBtn, 150);
    lv_obj_set_height(homeBtn, 50);
    lv_obj_set_style_pad_top(homeBtn, 20, 0);
    lv_obj_add_event_cb(homeBtn, homeButtonCallback, LV_EVENT_CLICKED, uiManager);
    
    lv_obj_t* btnLabel = lv_label_create(homeBtn);
    lv_label_set_text(btnLabel, "Back to List");
    lv_obj_center(btnLabel);
    
    return screen;
}
