#ifndef USER_H
#define USER_H

#include <Arduino.h>

struct User {
    String student_id;
    String token;  // JWT token
    bool is_logged_in;
    
    User() : is_logged_in(false) {}
    
    void clear() {
        student_id = "";
        token = "";
        is_logged_in = false;
    }
};

#endif // USER_H
