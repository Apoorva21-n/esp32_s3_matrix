#include <Arduino.h>
#include <WiFi.h>
#include <ESPAsyncWebServer.h>
#include <ArduinoJson.h>
#include "web_server.h"
#include "index_html.h"
#include "imu_logic.h"

AsyncWebServer server(80);

const char* ssid = "Simmmm:)";
const char* password = "sim10111001";

void initWebServer() {
    // Station Mode (Connect to Router)
    WiFi.mode(WIFI_STA);
    WiFi.begin(ssid, password);
    
    Serial.print("Connecting to WiFi...");
    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
    }
    Serial.println();
    Serial.print("Connected! IP Address: ");
    Serial.println(WiFi.localIP());

    server.on("/", HTTP_GET, [](AsyncWebServerRequest *request){
        request->send(200, "text/html", index_html);
    });

    server.on("/data", HTTP_GET, [](AsyncWebServerRequest *request){
        IMUData data = getIMUData();
        
        JsonDocument doc;
        doc["direction"] = data.directionStr;
        doc["heading"] = data.heading;
        doc["motion"] = data.motionState;
        
        JsonObject tilt = doc["tilt"].to<JsonObject>();
        tilt["x"] = data.accX;
        tilt["y"] = data.accY;
        tilt["z"] = data.accZ;
        
        String json;
        serializeJson(doc, json);
        request->send(200, "application/json", json);
    });

    server.begin();
}
