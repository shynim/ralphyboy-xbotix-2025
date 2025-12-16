#include <Arduino.h>
#include "VoltageSensor.h"

VoltageSensor cellSensor(A0, 60);

void setup()
{
    Serial.begin(9600);

    Serial.println("Ensure probes are shorted or on a dead cell.");
    Serial.println("Calibrating in 3 seconds...");
    delay(3000);

    cellSensor.calibrate();

    Serial.println("Ready to test.");
}

void loop()
{
    CellState status = cellSensor.read();

    switch (status)
    {
    case POSITIVE:
        Serial.println("Status: ALIVE (Positive Polarity +)");
        break;
    case NEGATIVE:
        Serial.println("Status: ALIVE (Reverse Polarity -)");
        break;
    case DEAD:
        Serial.println("Status: DEAD (0V)");
        break;
    }

    delay(500);
}
