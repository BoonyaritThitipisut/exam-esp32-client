#ifndef EXAM_INFO_H
#define EXAM_INFO_H

#include <Arduino.h>

// Lightweight struct for exam list (without questions)
struct ExamInfo {
    int id;
    String name;
    String description;
    int duration_minutes;
    String start_at;
    String end_at;
    bool is_available;
    
    ExamInfo() : id(0), duration_minutes(0), is_available(false) {}
    
    String getFormattedDuration() const {
        if (duration_minutes < 60) {
            return String(duration_minutes) + " นาที";
        } else {
            int hours = duration_minutes / 60;
            int mins = duration_minutes % 60;
            if (mins == 0) {
                return String(hours) + " ชม.";
            }
            return String(hours) + " ชม. " + String(mins) + " นาที";
        }
    }
    
    String getFormattedTimeRange() const {
        // Extract time from ISO format (e.g., "2024-01-28T10:00:00.000Z")
        String start_time = start_at.substring(11, 16); // HH:MM
        String end_time = end_at.substring(11, 16);
        return start_time + " - " + end_time;
    }
};

#endif // EXAM_INFO_H
