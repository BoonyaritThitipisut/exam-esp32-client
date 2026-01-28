#include "ui_manager.h"
#include "screens/login_screen.h"
#include "screens/question_screen.h"
#include "screens/result_screen.h"
#include "screens/exam_list_screen.h"
#include <algorithm>
#include <random>

UIManager::UIManager(APIClient* api, AuthAPI* auth, ExamAPI* exam) 
    : apiClient(api), authAPI(auth), examAPI(exam), 
      currentScreen(nullptr), currentScreenType(SCREEN_LOGIN),
      currentQuestionIndex(0), countdownTimer(nullptr), loadingOverlay(nullptr) {
}

UIManager::~UIManager() {
    if (countdownTimer) {
        lv_timer_del(countdownTimer);
    }
}

void UIManager::init() {
    // Initialize LVGL theme
    lv_theme_t* theme = lv_theme_default_init(
        lv_disp_get_default(),
        lv_palette_main(LV_PALETTE_BLUE),
        lv_palette_main(LV_PALETTE_RED),
        true,
        LV_FONT_DEFAULT
    );
    lv_disp_set_theme(lv_disp_get_default(), theme);
    
    // Show login screen
    showLoginScreen();
}

void UIManager::showLoginScreen() {
    if (currentScreen) {
        lv_obj_del(currentScreen);
    }
    
    currentScreenType = SCREEN_LOGIN;
    currentScreen = createLoginScreen(this, authAPI);
    lv_scr_load(currentScreen);
}

void UIManager::showExamListScreen() {
    if (currentScreen) {
        lv_obj_del(currentScreen);
    }
    
    showLoading("Fetching Exams...");
    lv_refr_now(NULL);
    
    currentScreenType = SCREEN_EXAM_LIST;
    currentScreen = createExamListScreen(this, examAPI);
    lv_scr_load(currentScreen);
    
    hideLoading();
}

void UIManager::startExamSession(int examId) {
    showLoading("Starting Exam...");
    
    // Use a timer to allow the UI to update before blocking operation
    // Note: In real logic, API calls should be async or handled in a way that doesn't block UI loop completely,
    // but on simple ESP32 structure, we often block. 
    // We cheat by forcing a redraw first.
    lv_refr_now(NULL);
    
    int examSessionId;
    if (examAPI->startExam(examId, examSessionId)) {
        currentExam.exam_session_id = examSessionId;
        
        showLoading("Loading Questions...");
        lv_refr_now(NULL);
        
        // Load questions (this will fetch questions and exam details)
        if (examAPI->getQuestions(currentExam)) {
            // Randomize question order
            if (currentExam.questions.size() > 0) {
                 std::random_device rd;
                 std::default_random_engine rng(rd());
                 std::shuffle(currentExam.questions.begin(), currentExam.questions.end(), rng);
            }
            
            currentQuestionIndex = 0;
            hideLoading();
            showQuestionScreen();
        } else {
            hideLoading();
            // Show error
            lv_obj_t* msg = lv_msgbox_create(NULL, "Error", "Failed to load questions", NULL, true);
            lv_obj_center(msg);
        }
    } else {
         hideLoading();
         // Show error
         lv_obj_t* msg = lv_msgbox_create(NULL, "Error", "Failed to start exam", NULL, true);
         lv_obj_center(msg);
    }
}

void UIManager::showQuestionScreen() {
    if (currentScreen) {
        lv_obj_del(currentScreen);
    }
    
    currentScreenType = SCREEN_QUESTION;
    currentScreen = createQuestionScreen(this, examAPI);
    lv_scr_load(currentScreen);
    
    // Start countdown timer
    startCountdown();
}

void UIManager::showResultScreen() {
    stopCountdown();
    
    if (currentScreen) {
        lv_obj_del(currentScreen);
    }
    
    currentScreenType = SCREEN_RESULT;
    currentScreen = createResultScreen(this);
    lv_scr_load(currentScreen);
}

void UIManager::nextQuestion() {
    if (currentQuestionIndex < currentExam.getTotalQuestions() - 1) {
        currentQuestionIndex++;
        showQuestionScreen();
    } else {
        // Last question - submit exam
        int score, total;
        if (examAPI->submitExam(score, total)) {
            showResultScreen();
        }
    }
}

void UIManager::previousQuestion() {
    if (currentQuestionIndex > 0) {
        currentQuestionIndex--;
        showQuestionScreen();
    }
}

void UIManager::startCountdown() {
    if (!countdownTimer) {
        countdownTimer = lv_timer_create(countdownCallback, 1000, this);
    }
}

void UIManager::stopCountdown() {
    if (countdownTimer) {
        lv_timer_del(countdownTimer);
        countdownTimer = nullptr;
    }
}

void UIManager::countdownCallback(lv_timer_t* timer) {
    UIManager* ui = (UIManager*)timer->user_data;
    
    // Check if time is up
    if (ui->currentExam.isTimeUp()) {
        // Auto-submit
        ui->showLoading("Time's Up!\nSubmitting...");
        lv_refr_now(NULL);
        
        int score, total;
        ui->examAPI->submitExam(score, total);
        
        ui->hideLoading();
        ui->showResultScreen();
    }
}

void UIManager::createLoadingOverlay() {
    loadingOverlay = lv_obj_create(lv_layer_top());
    lv_obj_set_size(loadingOverlay, LV_PCT(100), LV_PCT(100));
    lv_obj_set_style_bg_color(loadingOverlay, lv_color_black(), 0);
    lv_obj_set_style_bg_opa(loadingOverlay, LV_OPA_70, 0);
    lv_obj_set_flex_flow(loadingOverlay, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_flex_align(loadingOverlay, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    
    lv_obj_t* spinner = lv_spinner_create(loadingOverlay, 1000, 60);
    lv_obj_set_size(spinner, 64, 64);
    
    lv_obj_t* label = lv_label_create(loadingOverlay);
    lv_label_set_text(label, "Loading...");
    lv_obj_set_style_text_color(label, lv_color_white(), 0);
    lv_obj_set_style_text_font(label, &lv_font_montserrat_20, 0);
    lv_obj_set_style_pad_top(label, 20, 0);
    
    lv_obj_add_flag(loadingOverlay, LV_OBJ_FLAG_HIDDEN);
}

void UIManager::showLoading(const char* message) {
    if (!loadingOverlay) {
        createLoadingOverlay();
    }
    
    lv_obj_t* label = lv_obj_get_child(loadingOverlay, 1); // Index 1 is the label
    if (label) {
        lv_label_set_text(label, message);
    }
    
    lv_obj_clear_flag(loadingOverlay, LV_OBJ_FLAG_HIDDEN);
    lv_obj_move_foreground(loadingOverlay);
}

void UIManager::hideLoading() {
    if (loadingOverlay) {
        lv_obj_add_flag(loadingOverlay, LV_OBJ_FLAG_HIDDEN);
    }
}
