#ifndef AUTH_API_H
#define AUTH_API_H

#include "api_client.h"
#include "../models/user.h"

class AuthAPI {
private:
    APIClient* client;
    
public:
    AuthAPI(APIClient* apiClient);
    
    // Login with student_id and password
    bool login(const String& studentId, const String& password, User& user);
    
    // Logout (clear token)
    void logout(User& user);
};

#endif // AUTH_API_H
