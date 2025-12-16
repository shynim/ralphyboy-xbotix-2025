#ifndef BUTTON_H
#define BUTTON_H

#include "ButtonBase.h"

class Button : public ButtonBase
{
private:
    byte pin;

public:
    Button(byte pin);
    virtual bool readRaw() override;
};

#endif