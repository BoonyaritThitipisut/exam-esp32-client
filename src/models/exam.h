#ifndef EXAM_H
#define EXAM_H

#include <Arduino.h>
#include <vector>
#include "question.h"

struct Exam {
    int id;
    String name;
    String description;
    int duration_minutes;
    String start_at;
    String end_at;
    std::vector<Question> questions;
    
    // Session info
    int exam_session_id;
    unsigned long start_time_millis;
    unsigned long expires_at_millis;
    int remaining_seconds;
    bool is_active;
    
    Exam() : id(0), duration_minutes(0), exam_session_id(0), 
             start_time_millis(0), expires_at_millis(0), 
             remaining_seconds(0), is_active(false) {}
    
    int getTotalQuestions() const {
        return questions.size();
    }
    
    int getAnsweredCount() const {
        int count = 0;
        for (const auto& q : questions) {
            if (q.isAnswered()) count++;
        }
        return count;
    }
    
    bool isTimeUp() const {
        return millis() >= expires_at_millis;
    }
    
    int getRemainingSeconds() const {
        if (expires_at_millis == 0) return 0;
        unsigned long now = millis();
        if (now >= expires_at_millis) return 0;
        return (expires_at_millis - now) / 1000;
    }
};

#endif // EXAM_H
