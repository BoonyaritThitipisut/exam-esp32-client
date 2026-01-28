#include "exam_api.h"

ExamAPI::ExamAPI(APIClient* apiClient) : client(apiClient) {
}

bool ExamAPI::getAvailableExams(std::vector<ExamInfo>& exams) {
    StaticJsonDocument<8192> response;  // Buffer for exam list
    
    if (client->get(API_EXAM_AVAILABLE, response)) {
        if (response["ok"] == true) {
            exams.clear();
            
            JsonArray examsArray = response["exams"];
            
            for (JsonObject examObj : examsArray) {
                ExamInfo info;
                info.id = examObj["id"];
                info.name = examObj["name"].as<String>();
                info.description = examObj["description"].as<String>();
                info.duration_minutes = examObj["duration_minutes"];
                info.start_at = examObj["start_at"].as<String>();
                info.end_at = examObj["end_at"].as<String>();
                info.is_available = examObj["is_available"] | true;
                
                exams.push_back(info);
            }
            
            Serial.print("Found ");
            Serial.print(exams.size());
            Serial.println(" available exams");
            return true;
        } else {
            Serial.print("Get exams failed: ");
            Serial.println(response["error"].as<String>());
        }
    }
    
    return false;
}


bool ExamAPI::startExam(int examId, int& examSessionId) {
    StaticJsonDocument<256> payload;
    payload["exam_id"] = examId;
    
    StaticJsonDocument<1024> response;
    
    if (client->post(API_EXAM_START, payload, response)) {
        if (response["ok"] == true) {
            examSessionId = response["exam_session_id"];
            Serial.print("Exam started! Session ID: ");
            Serial.println(examSessionId);
            return true;
        } else {
            Serial.print("Start exam failed: ");
            Serial.println(response["error"].as<String>());
        }
    }
    
    return false;
}

bool ExamAPI::getExamStatus(int& remainingSeconds, bool& isFinished) {
    StaticJsonDocument<1024> response;
    
    if (client->get(API_EXAM_STATUS, response)) {
        if (response["ok"] == true) {
            remainingSeconds = response["remaining_seconds"];
            isFinished = response["is_finished"];
            return true;
        }
    }
    
    return false;
}

bool ExamAPI::getQuestions(Exam& exam) {
    StaticJsonDocument<16384> response;  // Large buffer for questions
    
    if (client->get(API_EXAM_QUESTIONS, response)) {
        if (response["ok"] == true) {
            exam.questions.clear();
            
            JsonArray questionsArray = response["questions"];
            
            for (JsonObject qObj : questionsArray) {
                Question q;
                q.id = qObj["id"];
                q.question_text = qObj["text"].as<String>();
                q.question_type = qObj["type"].as<String>();
                
                // Parse choices
                JsonArray choicesArray = qObj["choices"];
                for (JsonObject cObj : choicesArray) {
                    Choice c;
                    c.id = cObj["id"];
                    c.choice_text = cObj["choice_text"].as<String>();
                    c.selected = false;
                    q.choices.push_back(c);
                }
                
                exam.questions.push_back(q);
            }
            
            Serial.print("Loaded ");
            Serial.print(exam.questions.size());
            Serial.println(" questions");
            return true;
        }
    }
    
    return false;
}

bool ExamAPI::submitAnswer(int questionId, const std::vector<int>& choiceIds) {
    StaticJsonDocument<512> payload;
    payload["question_id"] = questionId;
    
    JsonArray choicesArray = payload.createNestedArray("choice_ids");
    for (int id : choiceIds) {
        choicesArray.add(id);
    }
    
    StaticJsonDocument<512> response;
    
    if (client->post(API_EXAM_ANSWER, payload, response)) {
        if (response["ok"] == true) {
            Serial.print("Answer submitted for question ");
            Serial.println(questionId);
            return true;
        }
    }
    
    return false;
}

bool ExamAPI::submitExam(int& score, int& total) {
    StaticJsonDocument<256> payload;  // Empty payload
    StaticJsonDocument<1024> response;
    
    if (client->post(API_EXAM_SUBMIT, payload, response)) {
        if (response["ok"] == true) {
            score = response["score"];
            total = response["total"];
            Serial.print("Exam submitted! Score: ");
            Serial.print(score);
            Serial.print("/");
            Serial.println(total);
            return true;
        }
    }
    
    return false;
}

bool ExamAPI::uploadHandwriting(int questionId, const uint8_t* imageData, size_t imageSize) {
    if (!imageData || imageSize == 0) {
        Serial.println("Invalid image data");
        return false;
    }
    
    Serial.print("Uploading handwriting for question ");
    Serial.print(questionId);
    Serial.print(", size: ");
    Serial.print(imageSize);
    Serial.println(" bytes");
    
    // Create endpoint with question_id parameter
    String endpoint = String(API_EXAM_UPLOAD) + "?question_id=" + String(questionId);
    
    StaticJsonDocument<512> response;
    
    if (client->postMultipart(endpoint, imageData, imageSize, response)) {
        if (response["ok"] == true) {
            Serial.println("Handwriting uploaded successfully");
            return true;
        } else {
            Serial.print("Upload failed: ");
            Serial.println(response["error"].as<String>());
        }
    } else {
        Serial.println("HTTP request failed");
    }
    
    return false;
}
