#ifndef IMU_LOGIC_H
#define IMU_LOGIC_H

#include <Arduino.h>
#include <SensorQMI8658.hpp>

struct IMUData {
    float accX, accY, accZ;
    float gyroX, gyroY, gyroZ;
    float pitch, roll;
    float heading; // 0-360
    String motionState; // STILL, SHAKING, ROTATING
    String directionStr; // N, NE, E, etc.
};

bool initIMU();
void updateIMU();
IMUData getIMUData();

#endif
