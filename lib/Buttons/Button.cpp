#include "Button.h"

Button::Button(byte pin) : ButtonBase(), pin(pin) // Call Base constructor
{
    pinMode(pin, INPUT_PULLUP);
}

bool Button::readRaw()
{
    return !digitalRead(pin); // active LOW
}