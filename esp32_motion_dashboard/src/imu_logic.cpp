#include "imu_logic.h"
#include <Wire.h>

// Define pins for QMI8658
#define IMU_SDA 11
#define IMU_SCL 12
#define IMU_INT1 8
#define IMU_INT2 9

SensorQMI8658 qmi;
IMUData currentData;

// Simple fusion or just basic calc
float calculateHeading(float mx, float my) {
    // Without a magnetometer, heading is relative to start or estimated from gyro integration
    // For this demo, we might simulated heading or use gyro Z integration if magnetometer is missing.
    // However, the prompt implies "compass heading", which usually needs a magnetometer. 
    // The QMI8658 is a 6-axis IMU (Acc+Gyro). It DOES NOT have a magnetometer.
    // We will estimate "heading" based on relative gyro Z rotation for demonstration,
    // or we might need to rely on the user understanding it drifts.
    // OPTION: We can calculate "Tilt Heading" if the device is vertical? 
    // Let's implement Gyro integration for Z-axis relative heading.
    return 0.0;
}

// Variables for motion detection
float lastAccTotal = 0;
unsigned long lastShakeTime = 0;
float gyroZIntegral = 0;
unsigned long lastUpdate = 0;

bool initIMU() {
    Wire.begin(IMU_SDA, IMU_SCL);
    
    if (!qmi.init(Wire, IMU_SDA, IMU_SCL, QMI8658_L_SLAVE_ADDRESS)) {
        Serial.println("Failed to find QMI8658 - trying high address");
        if (!qmi.init(Wire, IMU_SDA, IMU_SCL, QMI8658_H_SLAVE_ADDRESS)) {
             return false;
        }
    }

    qmi.configAccelerometer(SensorQMI8658::ACC_RANGE_4G, SensorQMI8658::ACC_ODR_125Hz, SensorQMI8658::LPF_MODE_0); 
    qmi.configGyroscope(SensorQMI8658::GYR_RANGE_1024DPS, SensorQMI8658::GYR_ODR_112_1Hz, SensorQMI8658::LPF_MODE_0); 
    
    
    qmi.enableGyroscope();
    qmi.enableAccelerometer();
    
    // Check WHO_AM_I
    Serial.printf("QMI8658 ID: 0x%x\n", qmi.getChipID());

    lastUpdate = millis();
    return true;
}

void updateIMU() {
    if (qmi.getDataReady()) {
        float ax, ay, az, gx, gy, gz;
        qmi.getAccelerometer(ax, ay, az);
        qmi.getGyroscope(gx, gy, gz);

        currentData.accX = ax;
        currentData.accY = ay;
        currentData.accZ = az;
        currentData.gyroX = gx;
        currentData.gyroY = gy;
        currentData.gyroZ = gz;

        // Calculate Pitch and Roll (in degrees)
        currentData.pitch = atan2(ay, sqrt(ax * ax + az * az)) * 180.0 / PI;
        currentData.roll = atan2(-ax, sqrt(ay * ay + az * az)) * 180.0 / PI;

        // Heading Calculation (Relative via Gyro Integration)
        unsigned long now = millis();
        float dt = (now - lastUpdate) / 1000.0;
        lastUpdate = now;

        if (abs(gz) > 1.0) { // Deadband
            gyroZIntegral += gz * dt;
        }
        
        // Normalize to 0-360
        float heading = gyroZIntegral;
        while (heading < 0) heading += 360;
        while (heading >= 360) heading -= 360;
        currentData.heading = heading;

        // Direction String
        if (heading >= 337.5 || heading < 22.5) currentData.directionStr = "North";
        else if (heading >= 22.5 && heading < 67.5) currentData.directionStr = "NE";
        else if (heading >= 67.5 && heading < 112.5) currentData.directionStr = "East";
        else if (heading >= 112.5 && heading < 157.5) currentData.directionStr = "SE";
        else if (heading >= 157.5 && heading < 202.5) currentData.directionStr = "South";
        else if (heading >= 202.5 && heading < 247.5) currentData.directionStr = "SW";
        else if (heading >= 247.5 && heading < 292.5) currentData.directionStr = "West";
        else if (heading >= 292.5 && heading < 337.5) currentData.directionStr = "NW";


        // Motion Detection
        float accTotal = sqrt(ax*ax + ay*ay + az*az);
        float deltaAcc = abs(accTotal - lastAccTotal);
        lastAccTotal = accTotal;

        if (deltaAcc > 0.5) { // Threshold for shaking
            currentData.motionState = "SHAKING";
            lastShakeTime = millis();
            // Optional: Reset Heading on persistent shake to re-calibrate "Forward"
            // gyroZIntegral = 0; 
        } else if (abs(gz) > 20.0) {
            currentData.motionState = "ROTATING";
            // Check if stuck at 180? No, just ensure integral works.
            // If the user sees ONLY down arrow (South), that means heading is stuck between 135 and 225.
            // Initial heading is 0 (North). 
            // Maybe the GyroZ Offset is high?
        } else if (millis() - lastShakeTime > 500) {
            currentData.motionState = "STILL";
        }
    }
}

IMUData getIMUData() {
    return currentData;
}
