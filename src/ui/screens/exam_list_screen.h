#ifndef EXAM_LIST_SCREEN_H
#define EXAM_LIST_SCREEN_H

#include <lvgl.h>

class UIManager;
class ExamAPI;

lv_obj_t* createExamListScreen(UIManager* uiManager, ExamAPI* examAPI);

#endif // EXAM_LIST_SCREEN_H
