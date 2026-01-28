#ifndef UI_MANAGER_H
#define UI_MANAGER_H

#include <lvgl.h>
#include "../models/user.h"
#include "../models/exam.h"
#include "../api/api_client.h"
#include "../api/auth_api.h"
#include "../api/exam_api.h"

enum Screen {
    SCREEN_LOGIN,
    SCREEN_EXAM_LIST,
    SCREEN_QUESTION,
    SCREEN_RESULT
};

class UIManager {
private:
    lv_obj_t* currentScreen;
    Screen currentScreenType;
    
    // API clients
    APIClient* apiClient;
    AuthAPI* authAPI;
    ExamAPI* examAPI;
    
    // Data
    User currentUser;
    Exam currentExam;
    int currentQuestionIndex;
    
    // Timer for countdown
    lv_timer_t* countdownTimer;
    
public:
    UIManager(APIClient* api, AuthAPI* auth, ExamAPI* exam);
    ~UIManager();
    
    void init();
    void showLoginScreen();
    void showExamListScreen();
    void showQuestionScreen();
    void showResultScreen();
    
    // Getters
    User& getCurrentUser() { return currentUser; }
    Exam& getCurrentExam() { return currentExam; }
    int getCurrentQuestionIndex() { return currentQuestionIndex; }
    
    // Navigation
    void nextQuestion();
    void previousQuestion();
    
    void startExamSession(int examId);
    
    // Timer
    void startCountdown();
    void stopCountdown();
    static void countdownCallback(lv_timer_t* timer);
    
    // Loading State
    void showLoading(const char* message);
    void hideLoading();
    
private:
    lv_obj_t* loadingOverlay;
    void createLoadingOverlay();
};

#endif // UI_MANAGER_H
