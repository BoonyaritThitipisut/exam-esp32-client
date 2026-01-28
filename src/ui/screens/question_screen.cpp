#include "question_screen.h"
#include "../widgets/canvas_widget.h"
#include "../utils/image_utils.h"

static UIManager* g_uiManager = nullptr;
static ExamAPI* g_examAPI = nullptr;
static lv_obj_t* g_timerLabel = nullptr;
static lv_obj_t* g_questionLabel = nullptr;
static lv_obj_t* g_choicesContainer = nullptr;
static lv_obj_t* g_canvasContainer = nullptr;
static lv_obj_t* g_writingCanvas = nullptr;
static std::vector<lv_obj_t*> g_choiceCheckboxes;

static void updateTimer() {
    Exam& exam = g_uiManager->getCurrentExam();
    int remaining = exam.getRemainingSeconds();
    
    int minutes = remaining / 60;
    int seconds = remaining % 60;
    
    char timeStr[32];
    sprintf(timeStr, "Time: %02d:%02d", minutes, seconds);
    lv_label_set_text(g_timerLabel, timeStr);
    
    // Change color if less than 5 minutes
    if (remaining < 300) {
        lv_obj_set_style_text_color(g_timerLabel, lv_color_hex(0xF44336), 0);
    }
}

static void choiceCallback(lv_event_t* e) {
    lv_event_code_t code = lv_event_get_code(e);
    
    if (code == LV_EVENT_VALUE_CHANGED) {
        lv_obj_t* checkbox = lv_event_get_target(e);
        int choiceIndex = (int)(intptr_t)lv_event_get_user_data(e);
        
        Exam& exam = g_uiManager->getCurrentExam();
        int qIndex = g_uiManager->getCurrentQuestionIndex();
        Question& question = exam.questions[qIndex];
        
        bool isChecked = lv_obj_has_state(checkbox, LV_STATE_CHECKED);
        question.choices[choiceIndex].selected = isChecked;
        
        // For MCQ, uncheck other choices
        if (question.question_type == "mcq" && isChecked) {
            for (size_t i = 0; i < g_choiceCheckboxes.size(); i++) {
                if (i != choiceIndex) {
                    lv_obj_clear_state(g_choiceCheckboxes[i], LV_STATE_CHECKED);
                    question.choices[i].selected = false;
                }
            }
        }
    }
}

static void clearButtonCallback(lv_event_t* e) {
    if (g_writingCanvas) {
        clear_canvas(g_writingCanvas);
    }
}

static void nextButtonCallback(lv_event_t* e) {
    lv_event_code_t code = lv_event_get_code(e);
    
    if (code == LV_EVENT_CLICKED) {
        Exam& exam = g_uiManager->getCurrentExam();
        int qIndex = g_uiManager->getCurrentQuestionIndex();
        Question& question = exam.questions[qIndex];
        
        if (question.isHandwriting()) {
             // Handle Handwriting Submit
             if (g_writingCanvas) {
                 lv_img_dsc_t* img = lv_canvas_get_img(g_writingCanvas);
                 if (img && img->data) {
                     int width = img->header.w;
                     int height = img->header.h;
                     
                     Serial.print("Converting canvas: ");
                     Serial.print(width);
                     Serial.print("x");
                     Serial.println(height);
                     
                     // Convert RGB565 to RGB888
                     size_t rgb888Size;
                     uint8_t* rgb888Data = convertRGB565toRGB888((lv_color_t*)img->data, width, height, rgb888Size);
                     
                     if (rgb888Data) {
                         // Create BMP file
                         size_t bmpSize;
                         uint8_t* bmpData = createBMPFromRGB888(rgb888Data, width, height, bmpSize);
                         
                         if (bmpData) {
                             // Upload BMP file
                             bool uploaded = g_examAPI->uploadHandwriting(question.id, bmpData, bmpSize);
                             
                             if (uploaded) {
                                 // Mark as answered
                                 question.drawing_data = "uploaded";
                             }
                             
                             free(bmpData);
                         } else {
                             Serial.println("Failed to create BMP");
                         }
                         
                         free(rgb888Data);
                     } else {
                         Serial.println("Failed to convert RGB565 to RGB888");
                     }
                 }
             }
        } else {
            // Collect selected choices
            question.selected_choice_ids.clear();
            for (const auto& choice : question.choices) {
                if (choice.selected) {
                    question.selected_choice_ids.push_back(choice.id);
                }
            }
            
            // Submit answer
            if (question.selected_choice_ids.size() > 0) {
                g_examAPI->submitAnswer(question.id, question.selected_choice_ids);
            }
        }
        
        // Move to next question
        g_uiManager->nextQuestion();
    }
}

static void prevButtonCallback(lv_event_t* e) {
    lv_event_code_t code = lv_event_get_code(e);
    if (code == LV_EVENT_CLICKED) {
        g_uiManager->previousQuestion();
    }
}

lv_obj_t* createQuestionScreen(UIManager* uiManager, ExamAPI* examAPI) {
    g_uiManager = uiManager;
    g_examAPI = examAPI;
    g_choiceCheckboxes.clear();
    
    Exam& exam = uiManager->getCurrentExam();
    int qIndex = uiManager->getCurrentQuestionIndex();
    Question& question = exam.questions[qIndex];
    
    lv_obj_t* screen = lv_obj_create(NULL);
    lv_obj_set_style_bg_color(screen, lv_color_hex(0xFFFFFF), 0);
    
    // Header with timer
    lv_obj_t* header = lv_obj_create(screen);
    lv_obj_set_size(header, LV_PCT(100), 60);
    lv_obj_align(header, LV_ALIGN_TOP_MID, 0, 0);
    lv_obj_set_style_bg_color(header, lv_color_hex(0x2196F3), 0);
    lv_obj_set_style_radius(header, 0, 0);
    
    // Timer label
    g_timerLabel = lv_label_create(header);
    lv_obj_set_style_text_color(g_timerLabel, lv_color_hex(0xFFFFFF), 0);
    lv_obj_set_style_text_font(g_timerLabel, &lv_font_montserrat_20, 0);
    lv_obj_align(g_timerLabel, LV_ALIGN_RIGHT_MID, -10, 0);
    updateTimer();
    
    // Question counter
    lv_obj_t* counterLabel = lv_label_create(header);
    char counterText[32];
    sprintf(counterText, "Question %d/%d", qIndex + 1, exam.getTotalQuestions());
    lv_label_set_text(counterLabel, counterText);
    lv_obj_set_style_text_color(counterLabel, lv_color_hex(0xFFFFFF), 0);
    lv_obj_set_style_text_font(counterLabel, &lv_font_montserrat_16, 0);
    lv_obj_align(counterLabel, LV_ALIGN_LEFT_MID, 10, 0);
    
    // Content container
    lv_obj_t* content = lv_obj_create(screen);
    lv_obj_set_size(content, LV_PCT(90), LV_PCT(75));
    lv_obj_align(content, LV_ALIGN_CENTER, 0, 10);
    lv_obj_set_flex_flow(content, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_all(content, 20, 0);
    lv_obj_set_scrollbar_mode(content, LV_SCROLLBAR_MODE_AUTO);
    
    // Question text
    g_questionLabel = lv_label_create(content);
    lv_label_set_text(g_questionLabel, question.question_text.c_str());
    lv_label_set_long_mode(g_questionLabel, LV_LABEL_LONG_WRAP);
    lv_obj_set_width(g_questionLabel, LV_PCT(100));
    lv_obj_set_style_text_font(g_questionLabel, &lv_font_montserrat_18, 0);
    lv_obj_set_style_pad_bottom(g_questionLabel, 20, 0);
    
    if (question.isHandwriting()) {
        // Create Canvas for Handwriting
        g_canvasContainer = lv_obj_create(content);
        lv_obj_set_size(g_canvasContainer, LV_PCT(100), 250); // Fixed height for area
        lv_obj_set_flex_flow(g_canvasContainer, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_pad_all(g_canvasContainer, 5, 0);
        lv_obj_set_style_bg_color(g_canvasContainer, lv_color_hex(0xEEEEEE), 0);
        
        // Canvas (300x200 or fitting)
        // Note: large canvas uses lot of RAM. Watch out on ESP32.
        g_writingCanvas = create_drawing_canvas(g_canvasContainer, 280, 200);
        lv_obj_center(g_writingCanvas);
        
        // Clear Button
        lv_obj_t* clearBtn = lv_btn_create(g_canvasContainer);
        lv_obj_set_size(clearBtn, 80, 30);
        lv_obj_add_event_cb(clearBtn, clearButtonCallback, LV_EVENT_CLICKED, nullptr);
        lv_obj_t* clrLabel = lv_label_create(clearBtn);
        lv_label_set_text(clrLabel, "Clear");
        lv_obj_center(clrLabel);
        
    } else {
        // Choices container
        g_choicesContainer = lv_obj_create(content);
        lv_obj_set_size(g_choicesContainer, LV_PCT(100), LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(g_choicesContainer, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_pad_all(g_choicesContainer, 10, 0);
        lv_obj_set_style_bg_color(g_choicesContainer, lv_color_hex(0xF5F5F5), 0);
        
        // Create choice checkboxes
        for (size_t i = 0; i < question.choices.size(); i++) {
            lv_obj_t* checkbox = lv_checkbox_create(g_choicesContainer);
            lv_checkbox_set_text(checkbox, question.choices[i].choice_text.c_str());
            lv_obj_set_width(checkbox, LV_PCT(100));
            lv_obj_set_style_pad_all(checkbox, 10, 0);
            
            if (question.choices[i].selected) {
                lv_obj_add_state(checkbox, LV_STATE_CHECKED);
            }
            
            lv_obj_add_event_cb(checkbox, choiceCallback, LV_EVENT_VALUE_CHANGED, (void*)(intptr_t)i);
            g_choiceCheckboxes.push_back(checkbox);
        }
    }
    
    // Next button
    lv_obj_t* nextBtn = lv_btn_create(screen);
    lv_obj_set_size(nextBtn, LV_PCT(30), 50);
    lv_obj_align(nextBtn, LV_ALIGN_BOTTOM_RIGHT, -20, -20);
    lv_obj_add_event_cb(nextBtn, nextButtonCallback, LV_EVENT_CLICKED, nullptr);
    
    lv_obj_t* nextBtnLabel = lv_label_create(nextBtn);
    if (qIndex == exam.getTotalQuestions() - 1) {
        lv_label_set_text(nextBtnLabel, "Submit");
        lv_obj_set_style_bg_color(nextBtn, lv_color_hex(0x4CAF50), 0);
    } else {
        lv_label_set_text(nextBtnLabel, "Next");
    }
    lv_obj_center(nextBtnLabel);
    
    // Previous button (only if not first question)
    if (qIndex > 0) {
        lv_obj_t* prevBtn = lv_btn_create(screen);
        lv_obj_set_size(prevBtn, LV_PCT(30), 50);
        lv_obj_align(prevBtn, LV_ALIGN_BOTTOM_LEFT, 20, -20);
        lv_obj_set_style_bg_color(prevBtn, lv_color_hex(0x9E9E9E), 0);
        lv_obj_add_event_cb(prevBtn, prevButtonCallback, LV_EVENT_CLICKED, nullptr);
        
        lv_obj_t* prevBtnLabel = lv_label_create(prevBtn);
        lv_label_set_text(prevBtnLabel, "Previous");
        lv_obj_center(prevBtnLabel);
    }
    
    return screen;
}
