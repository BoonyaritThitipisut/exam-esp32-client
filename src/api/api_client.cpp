#include "api_client.h"

APIClient::APIClient() : baseURL(API_BASE_URL) {
}

APIClient::~APIClient() {
    http.end();
}

bool APIClient::connectWiFi() {
    Serial.println("Connecting to WiFi...");
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
    
    int attempts = 0;
    while (WiFi.status() != WL_CONNECTED && attempts < 20) {
        delay(500);
        Serial.print(".");
        attempts++;
    }
    
    if (WiFi.status() == WL_CONNECTED) {
        Serial.println("\nWiFi connected!");
        Serial.print("IP address: ");
        Serial.println(WiFi.localIP());
        return true;
    }
    
    Serial.println("\nWiFi connection failed!");
    return false;
}

bool APIClient::isConnected() {
    return WiFi.status() == WL_CONNECTED;
}

void APIClient::setAuthToken(const String& token) {
    authToken = token;
}

String APIClient::getAuthToken() const {
    return authToken;
}

void APIClient::addAuthHeader() {
    if (authToken.length() > 0) {
        http.addHeader("Authorization", "Bearer " + authToken);
    }
}

bool APIClient::get(const String& endpoint, JsonDocument& response) {
    String url = baseURL + endpoint;
    http.begin(url);
    http.setTimeout(API_TIMEOUT);
    addAuthHeader();
    
    int httpCode = http.GET();
    
    if (httpCode > 0) {
        String payload = http.getString();
        DeserializationError error = deserializeJson(response, payload);
        http.end();
        
        if (error) {
            Serial.print("JSON parse error: ");
            Serial.println(error.c_str());
            return false;
        }
        
        return httpCode == 200;
    }
    
    http.end();
    return false;
}

bool APIClient::post(const String& endpoint, const JsonDocument& payload, JsonDocument& response) {
    String url = baseURL + endpoint;
    String jsonString;
    serializeJson(payload, jsonString);
    
    http.begin(url);
    http.setTimeout(API_TIMEOUT);
    http.addHeader("Content-Type", "application/json");
    addAuthHeader();
    
    int httpCode = http.POST(jsonString);
    
    if (httpCode > 0) {
        String responsePayload = http.getString();
        DeserializationError error = deserializeJson(response, responsePayload);
        http.end();
        
        if (error) {
            Serial.print("JSON parse error: ");
            Serial.println(error.c_str());
            return false;
        }
        
        return httpCode == 200 || httpCode == 201;
    }
    
    http.end();
    return false;
}

bool APIClient::postMultipart(const String& endpoint, const uint8_t* data, size_t len, JsonDocument& response) {
    String url = baseURL + endpoint;
    
    // Generate boundary
    String boundary = "----WebKitFormBoundary7MA4YWxkTrZu0gW";
    
    // Build multipart body
    String header = "--" + boundary + "\r\n";
    header += "Content-Disposition: form-data; name=\"image\"; filename=\"drawing.raw\"\r\n";
    header += "Content-Type: application/octet-stream\r\n\r\n";
    
    String footer = "\r\n--" + boundary + "--\r\n";
    
    // Calculate total length
    size_t totalLen = header.length() + len + footer.length();
    
    // Allocate buffer for complete multipart data
    uint8_t* multipartData = (uint8_t*)malloc(totalLen);
    if (!multipartData) {
        Serial.println("Failed to allocate memory for multipart data");
        return false;
    }
    
    // Copy header
    memcpy(multipartData, header.c_str(), header.length());
    // Copy image data
    memcpy(multipartData + header.length(), data, len);
    // Copy footer
    memcpy(multipartData + header.length() + len, footer.c_str(), footer.length());
    
    http.begin(url);
    http.setTimeout(API_TIMEOUT * 3); // Longer timeout for file upload
    http.addHeader("Content-Type", "multipart/form-data; boundary=" + boundary);
    addAuthHeader();
    
    int httpCode = http.POST(multipartData, totalLen);
    
    free(multipartData);
    
    if (httpCode > 0) {
        String payload = http.getString();
        DeserializationError error = deserializeJson(response, payload);
        http.end();
        
        if (error) {
            Serial.print("JSON parse error: ");
            Serial.println(error.c_str());
            return false;
        }
        
        return httpCode == 200 || httpCode == 201;
    }
    
    http.end();
    return false;
}
