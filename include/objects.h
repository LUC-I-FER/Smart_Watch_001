#ifndef COMMON_H
#define COMMON_H

#include <Arduino.h>

enum WatchFace {
    FACE_ANALOG,
    FACE_DIGITAL,
    FACE_MINIMAL
};

enum ActivityState {
    STATE_IDLE,
    STATE_WALKING,
    STATE_RUNNING,
    STATE_SLEEPING
};

struct SensorData {
    float accelX, accelY, accelZ;
    float gyroX, gyroY, gyroZ;
    float temperature;
    uint32_t stepCount;
    ActivityState activity;
};

#endif