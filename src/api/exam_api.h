#ifndef EXAM_API_H
#define EXAM_API_H

#include "api_client.h"
#include "../models/exam.h"
#include "../models/exam_info.h"
#include <vector>

class ExamAPI {
private:
    APIClient* client;
    
public:
    ExamAPI(APIClient* apiClient);
    
    // Get available exams
    bool getAvailableExams(std::vector<ExamInfo>& exams);
    
    // Start exam and get session ID
    bool startExam(int examId, int& examSessionId);
    
    // Get exam status and remaining time
    bool getExamStatus(int& remainingSeconds, bool& isFinished);
    
    // Get all questions for current exam
    bool getQuestions(Exam& exam);
    
    // Submit answer for a question
    bool submitAnswer(int questionId, const std::vector<int>& choiceIds);
    
    // Submit entire exam
    bool submitExam(int& score, int& total);
    
    // Upload handwriting image
    bool uploadHandwriting(int questionId, const uint8_t* imageData, size_t imageSize);
};

#endif // EXAM_API_H
