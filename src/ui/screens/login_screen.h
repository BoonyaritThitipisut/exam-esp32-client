#ifndef LOGIN_SCREEN_H
#define LOGIN_SCREEN_H

#include <lvgl.h>
#include "../ui_manager.h"
#include "../../api/auth_api.h"

// Create login screen
lv_obj_t* createLoginScreen(UIManager* uiManager, AuthAPI* authAPI);

#endif // LOGIN_SCREEN_H
