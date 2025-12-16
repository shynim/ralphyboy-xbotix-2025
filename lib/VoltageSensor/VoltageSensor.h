#ifndef VOLTAGE_SENSOR_H
#define VOLTAGE_SENSOR_H

#include <Arduino.h>

enum CellState
{
    DEAD,
    POSITIVE,
    NEGATIVE
};

class VoltageSensor
{
private:
    int _pin;
    int _calibrationValue;
    int _threshold;

public:
    VoltageSensor(int pin, int threshold = 50);

    void calibrate();
    CellState read();
    int getRawReading();
};

#endif
