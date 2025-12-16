#include "VoltageSensor.h"

VoltageSensor::VoltageSensor(int pin, int threshold)
{
    _pin = pin;
    _threshold = threshold;
    _calibrationValue = 0;
}

void VoltageSensor::calibrate()
{
    long total = 0;
    int samples = 50;

    for (int i = 0; i < samples; i++)
    {
        total += analogRead(_pin);
        delay(5);
    }

    _calibrationValue = total / samples;

    Serial.print("Calibration Complete. Zero Point: ");
    Serial.println(_calibrationValue);
}

CellState VoltageSensor::read()
{
    int reading = analogRead(_pin);

    if ((reading - _calibrationValue) > _threshold)
    {
        return POSITIVE;
    }
    else if ((_calibrationValue - reading) > _threshold)
    {
        return NEGATIVE;
    }
    else
    {
        return DEAD;
    }
}

int VoltageSensor::getRawReading()
{
    return analogRead(_pin);
}
