#include "exam_list_screen.h"
#include "../ui_manager.h"
#include "../../api/exam_api.h"
#include "../../models/exam_info.h"
#include <vector>

static void exam_item_event_handler(lv_event_t* e) {
    lv_event_code_t code = lv_event_get_code(e);
    if (code == LV_EVENT_CLICKED) {
        int examId = (int)(intptr_t)lv_event_get_user_data(e);
        lv_obj_t* btn = lv_event_get_target(e);
        
        // Find the screen object to get UIManager
        lv_obj_t* screen = lv_obj_get_screen(btn);
        UIManager* uiManager = (UIManager*)lv_obj_get_user_data(screen);
        
        if (uiManager) {
            uiManager->startExamSession(examId);
        }
    }
}

static void refresh_list_event_handler(lv_event_t* e) {
    // Optional: Implement refresh logic
}

lv_obj_t* createExamListScreen(UIManager* uiManager, ExamAPI* examAPI) {
    // Create screen
    lv_obj_t* screen = lv_obj_create(NULL);
    lv_obj_set_user_data(screen, uiManager); // Store UIManager for callbacks
    
    // Set background color
    lv_obj_set_style_bg_color(screen, lv_color_hex(0xF0F2F5), 0);
    
    // Header container
    lv_obj_t* header = lv_obj_create(screen);
    lv_obj_set_size(header, log10(100), 60); // 100% width (using pct not supported in simple C++ call without lv_pct macro, usually lv_pct(100))
    // Wait, platformio might not define lv_pct if strictly C calls. 
    // using lv_pct(100) works in V8.
    lv_obj_set_width(header, LV_PCT(100));
    lv_obj_set_height(header, 60);
    lv_obj_set_style_bg_color(header, lv_color_hex(0xFFFFFF), 0);
    lv_obj_set_style_pad_all(header, 10, 0);
    lv_obj_align(header, LV_ALIGN_TOP_MID, 0, 0);
    
    // Title
    lv_obj_t* title_label = lv_label_create(header);
    lv_label_set_text(title_label, "Available Exams");
    lv_obj_set_style_text_font(title_label, &lv_font_montserrat_20, 0); // Assuming font exists, otherwise use default
    lv_obj_set_style_text_color(title_label, lv_color_hex(0x333333), 0);
    lv_obj_align(title_label, LV_ALIGN_LEFT_MID, 0, 0);
    
    // Refresh button? Maybe later.
    
    // Exam List Container
    lv_obj_t* list = lv_obj_create(screen);
    lv_obj_set_width(list, LV_PCT(100));
    lv_obj_set_height(list, LV_PCT(80)); // Remaining height
    lv_obj_align(list, LV_ALIGN_BOTTOM_MID, 0, 0);
    lv_obj_set_style_bg_color(list, lv_color_hex(0xF0F2F5), 0);
    lv_obj_set_style_border_width(list, 0, 0);
    lv_obj_set_flex_flow(list, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_flex_align(list, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_all(list, 10, 0);
    lv_obj_set_style_pad_row(list, 10, 0);

    // Fetch exams
    std::vector<ExamInfo> exams;
    if (examAPI->getAvailableExams(exams)) {
        if (exams.empty()) {
            lv_obj_t* empty_label = lv_label_create(list);
            lv_label_set_text(empty_label, "No exams available at this time.");
            lv_obj_set_style_text_color(empty_label, lv_color_hex(0x888888), 0);
            lv_obj_center(empty_label);
        } else {
            for (const auto& exam : exams) {
                // Create card for each exam
                lv_obj_t* card = lv_obj_create(list);
                lv_obj_set_width(card, LV_PCT(95));
                lv_obj_set_height(card, LV_SIZE_CONTENT);
                lv_obj_set_style_bg_color(card, lv_color_hex(0xFFFFFF), 0);
                lv_obj_set_style_radius(card, 10, 0);
                lv_obj_set_style_pad_all(card, 15, 0);
                
                // Exam Name
                lv_obj_t* name_label = lv_label_create(card);
                lv_label_set_text(name_label, exam.name.c_str());
                lv_obj_set_style_text_font(name_label, &lv_font_montserrat_14, 0); // Bold logic handled by font choice usually
                lv_obj_set_width(name_label, LV_PCT(100)); // Wrap text
                lv_obj_align(name_label, LV_ALIGN_TOP_LEFT, 0, 0);
                
                // Time/Duration details
                lv_obj_t* details_label = lv_label_create(card);
                String details = "Time: " + exam.getFormattedTimeRange() + "\nDuration: " + exam.getFormattedDuration();
                lv_label_set_text(details_label, details.c_str());
                lv_obj_set_style_text_color(details_label, lv_color_hex(0x666666), 0);
                lv_obj_set_style_text_font(details_label, &lv_font_montserrat_14, 0);
                lv_obj_align_to(details_label, name_label, LV_ALIGN_OUT_BOTTOM_LEFT, 0, 5);
                
                // Start Button
                lv_obj_t* btn = lv_btn_create(card);
                lv_obj_set_width(btn, 100);
                lv_obj_set_height(btn, 40);
                lv_obj_align(btn, LV_ALIGN_TOP_RIGHT, 0, 10);
                
                lv_obj_t* btn_label = lv_label_create(btn);
                
                if (exam.is_available) {
                    lv_label_set_text(btn_label, "Start");
                    lv_obj_set_style_bg_color(btn, lv_color_hex(0x2196F3), 0);
                    lv_obj_add_event_cb(btn, exam_item_event_handler, LV_EVENT_CLICKED, (void*)(intptr_t)exam.id);
                } else {
                    lv_label_set_text(btn_label, "Closed");
                    lv_obj_set_style_bg_color(btn, lv_color_hex(0xCCCCCC), 0);
                    lv_obj_clear_flag(btn, LV_OBJ_FLAG_CLICKABLE);
                }
                lv_obj_center(btn_label);
                
                // Layout adjustment for button vs text (simple absolute or align)
                // If text is long, it might overlap button.
                // Let request width of name label be 70%
                lv_obj_set_width(name_label, LV_PCT(65));
                lv_obj_set_width(details_label, LV_PCT(65));
            }
        }
    } else {
        lv_obj_t* error_label = lv_label_create(list);
        lv_label_set_text(error_label, "Failed to load exams.\nPlease check connection.");
        lv_obj_set_style_text_color(error_label, lv_palette_main(LV_PALETTE_RED), 0);
        lv_obj_center(error_label);
    }

    return screen;
}
