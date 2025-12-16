#include <Arduino.h>
#include "Button.h"

Button myBtn(4); // Button on Pin 4

void setup()
{
    Serial.begin(115200);
}

void loop()
{
    myBtn.update();

    // 1. Check for Double Press
    if (myBtn.doublePress())
    {
        Serial.println("Double Click");
    }
    // 2. Check for Confirmed Single Click (Bit 7)
    // DO NOT use risingEdge() here, or it will print twice
    else if (myBtn.clicked())
    {
        Serial.println("Single Click");
    }

    if (myBtn.hold())
    {
        Serial.println("Hold");
    }
}