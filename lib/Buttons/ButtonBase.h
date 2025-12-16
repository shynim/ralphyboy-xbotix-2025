#ifndef BUTTON_BASE_H
#define BUTTON_BASE_H

#include <Arduino.h>

class ButtonBase
{
protected:
    static const int debounce = 50;
    static const int holdTime = 800;        // Reduced slightly for better feel
    static const int doubleClickTime = 500; // Increased window for easier double clicks

    unsigned long lastDebounceTime;
    unsigned long pressStartTime;
    unsigned long lastClickTime;
    bool waitingForDoubleClick;

    // Bits: 0=State, 1=PreState, 2=Toggle, 3=RisingEdge, 4=FallingEdge,
    // 5=DoublePress, 6=Hold, 7=Clicked (Delayed Single)
    byte flags;

public:
    ButtonBase();
    virtual void update();
    virtual bool readRaw() = 0;

    bool state();
    bool risingEdge();
    bool fallingEdge();
    bool doublePress();
    bool hold();
    bool clicked();
};

#endif