#ifndef QUESTION_H
#define QUESTION_H

#include <Arduino.h>
#include <vector>

struct Choice {
    int id;
    String choice_text;
    bool selected;  // For tracking user selection
    
    Choice() : id(0), selected(false) {}
};

struct Question {
    int id;
    String question_text;
    String question_type;  // "mcq", "multi_mcq", "handwriting"
    std::vector<Choice> choices;
    std::vector<int> selected_choice_ids;  // User's answers
    String drawing_data;  // For handwriting questions (base64 encoded image)
    
    Question() : id(0) {}
    
    bool isMultipleChoice() const {
        return question_type == "mcq" || question_type == "multi_mcq";
    }
    
    bool isHandwriting() const {
        return question_type == "handwriting";
    }
    
    bool isAnswered() const {
        if (isHandwriting()) {
            return drawing_data.length() > 0;
        }
        return selected_choice_ids.size() > 0;
    }
};

#endif // QUESTION_H
