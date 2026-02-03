#ifndef MATRIX_DISPLAY_H
#define MATRIX_DISPLAY_H

#include <Arduino.h>
#include <FastLED.h>
#include "imu_logic.h"

void initMatrix();
void updateMatrix(IMUData data);

#endif
