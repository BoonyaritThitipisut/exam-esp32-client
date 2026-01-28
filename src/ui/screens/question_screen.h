#ifndef QUESTION_SCREEN_H
#define QUESTION_SCREEN_H

#include <lvgl.h>
#include "../ui_manager.h"
#include "../../api/exam_api.h"

// Create question screen
lv_obj_t* createQuestionScreen(UIManager* uiManager, ExamAPI* examAPI);

#endif // QUESTION_SCREEN_H
