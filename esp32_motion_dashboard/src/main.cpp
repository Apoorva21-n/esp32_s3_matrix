#include <Arduino.h>
#include <WiFi.h>
#include "imu_logic.h"
#include "matrix_display.h"
#include "web_server.h"

void setup() {
    Serial.begin(115200);
    // while(!Serial); 
    
    Serial.println("Starting ESP32 Motion Dashboard...");

    // Init IMU
    if (!initIMU()) {
        Serial.println("IMU Initialization Failed!");
    } else {
        Serial.println("IMU Initialized.");
    }

    // Init Matrix
    initMatrix();

    // Init Web Server
    initWebServer();
}

void loop() {
    updateIMU();
    IMUData data = getIMUData();

    // Update Matrix
    updateMatrix(data);

    // Debug Print (Optional, can increase interval)
    static unsigned long lastPrint = 0;
    if (millis() - lastPrint > 500) {
        lastPrint = millis();
        // Print GyroZ to debug "Down Arrow" issue (drift?)
        Serial.printf("H: %.1f, Gz: %.2f, Mot: %s, IP: %s\n", 
            data.heading, data.gyroZ, data.motionState.c_str(), WiFi.localIP().toString().c_str());
    }

    delay(20); // Small delay for loop stability
}
