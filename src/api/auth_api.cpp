#include "auth_api.h"

AuthAPI::AuthAPI(APIClient* apiClient) : client(apiClient) {
}

bool AuthAPI::login(const String& studentId, const String& password, User& user) {
    StaticJsonDocument<512> payload;
    payload["student_id"] = studentId;
    payload["password"] = password;
    
    StaticJsonDocument<1024> response;
    
    if (client->post(API_LOGIN, payload, response)) {
        if (response["ok"] == true) {
            user.student_id = studentId;
            user.token = response["token"].as<String>();
            user.is_logged_in = true;
            
            // Set token in client for future requests
            client->setAuthToken(user.token);
            
            Serial.println("Login successful!");
            return true;
        } else {
            Serial.print("Login failed: ");
            Serial.println(response["error"].as<String>());
        }
    }
    
    return false;
}

void AuthAPI::logout(User& user) {
    user.clear();
    client->setAuthToken("");
    Serial.println("Logged out");
}
