#ifndef API_CLIENT_H
#define API_CLIENT_H

#include <Arduino.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include "../config/wifi_config.h"

class APIClient {
private:
    String baseURL;
    String authToken;
    HTTPClient http;
    
public:
    APIClient();
    ~APIClient();
    
    // WiFi management
    bool connectWiFi();
    bool isConnected();
    
    // Authentication
    void setAuthToken(const String& token);
    String getAuthToken() const;
    
    // HTTP methods
    bool get(const String& endpoint, JsonDocument& response);
    bool post(const String& endpoint, const JsonDocument& payload, JsonDocument& response);
    bool postMultipart(const String& endpoint, const uint8_t* data, size_t len, JsonDocument& response);
    
private:
    void addAuthHeader();
    bool sendRequest(const String& method, const String& url, const String& payload, JsonDocument& response);
};

#endif // API_CLIENT_H
