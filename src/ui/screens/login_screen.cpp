#include "login_screen.h"

static UIManager* g_uiManager = nullptr;
static AuthAPI* g_authAPI = nullptr;
static lv_obj_t* g_studentIdInput = nullptr;
static lv_obj_t* g_passwordInput = nullptr;
static lv_obj_t* g_statusLabel = nullptr;

static void loginButtonCallback(lv_event_t* e) {
    lv_event_code_t code = lv_event_get_code(e);
    
    if (code == LV_EVENT_CLICKED) {
        const char* studentId = lv_textarea_get_text(g_studentIdInput);
        const char* password = lv_textarea_get_text(g_passwordInput);
        
        if (strlen(studentId) == 0 || strlen(password) == 0) {
            lv_label_set_text(g_statusLabel, "Please enter student ID and password");
            return;
        }
        
        lv_label_set_text(g_statusLabel, "Logging in...");
        lv_refr_now(NULL);
        
        User& user = g_uiManager->getCurrentUser();
        
        g_uiManager->showLoading("Logging in...");
        lv_refr_now(NULL);
        
        if (g_authAPI->login(String(studentId), String(password), user)) {
            // lv_label_set_text(g_statusLabel, "Login successful!");
            // No need for intermediate label if we switch screen fast, but let's keep it simple.
            
            // Fetch exams in background usually, but here we do it in next screen load.
            g_uiManager->hideLoading();
            g_uiManager->showExamListScreen();
        } else {
            g_uiManager->hideLoading();
            lv_label_set_text(g_statusLabel, "Login failed. Please try again.");
        }
    }
}

lv_obj_t* createLoginScreen(UIManager* uiManager, AuthAPI* authAPI) {
    g_uiManager = uiManager;
    g_authAPI = authAPI;
    
    lv_obj_t* screen = lv_obj_create(NULL);
    lv_obj_set_style_bg_color(screen, lv_color_hex(0xF0F0F0), 0);
    
    // Container
    lv_obj_t* container = lv_obj_create(screen);
    lv_obj_set_size(container, LV_PCT(80), LV_SIZE_CONTENT);
    lv_obj_center(container);
    lv_obj_set_flex_flow(container, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_flex_align(container, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_all(container, 20, 0);
    
    // Title
    lv_obj_t* title = lv_label_create(container);
    lv_label_set_text(title, "Exam System");
    lv_obj_set_style_text_font(title, &lv_font_montserrat_32, 0);
    lv_obj_set_style_text_color(title, lv_color_hex(0x2196F3), 0);
    
    // Subtitle
    lv_obj_t* subtitle = lv_label_create(container);
    lv_label_set_text(subtitle, "Student Login");
    lv_obj_set_style_text_font(subtitle, &lv_font_montserrat_20, 0);
    lv_obj_set_style_pad_top(subtitle, 10, 0);
    
    // Student ID label
    lv_obj_t* idLabel = lv_label_create(container);
    lv_label_set_text(idLabel, "Student ID:");
    lv_obj_set_style_pad_top(idLabel, 20, 0);
    lv_obj_align(idLabel, LV_ALIGN_LEFT_MID, 0, 0);
    
    // Student ID input
    g_studentIdInput = lv_textarea_create(container);
    lv_obj_set_width(g_studentIdInput, LV_PCT(100));
    lv_textarea_set_one_line(g_studentIdInput, true);
    lv_textarea_set_placeholder_text(g_studentIdInput, "Enter your student ID");
    
    // Password label
    lv_obj_t* pwdLabel = lv_label_create(container);
    lv_label_set_text(pwdLabel, "Password:");
    lv_obj_set_style_pad_top(pwdLabel, 10, 0);
    lv_obj_align(pwdLabel, LV_ALIGN_LEFT_MID, 0, 0);
    
    // Password input
    g_passwordInput = lv_textarea_create(container);
    lv_obj_set_width(g_passwordInput, LV_PCT(100));
    lv_textarea_set_one_line(g_passwordInput, true);
    lv_textarea_set_password_mode(g_passwordInput, true);
    lv_textarea_set_placeholder_text(g_passwordInput, "Enter your password");
    
    // Login button
    lv_obj_t* loginBtn = lv_btn_create(container);
    lv_obj_set_width(loginBtn, LV_PCT(100));
    lv_obj_set_height(loginBtn, 50);
    lv_obj_set_style_pad_top(loginBtn, 20, 0);
    lv_obj_add_event_cb(loginBtn, loginButtonCallback, LV_EVENT_CLICKED, nullptr);
    
    lv_obj_t* btnLabel = lv_label_create(loginBtn);
    lv_label_set_text(btnLabel, "Login");
    lv_obj_center(btnLabel);
    
    // Status label
    g_statusLabel = lv_label_create(container);
    lv_label_set_text(g_statusLabel, "");
    lv_obj_set_style_text_color(g_statusLabel, lv_color_hex(0xF44336), 0);
    lv_obj_set_style_pad_top(g_statusLabel, 10, 0);
    
    return screen;
}
