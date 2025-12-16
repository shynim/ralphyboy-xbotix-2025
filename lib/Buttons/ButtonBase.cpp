#include "ButtonBase.h"

ButtonBase::ButtonBase() : lastDebounceTime(0), pressStartTime(0), lastClickTime(0), waitingForDoubleClick(false), flags(0) {}

void ButtonBase::update()
{
    bool raw = readRaw();
    unsigned long now = millis();

    // 1. Debounce
    if (now - lastDebounceTime > debounce)
    {
        if (raw != bitRead(flags, 0))
        {
            lastDebounceTime = now;
            bitWrite(flags, 0, raw);
        }
    }

    bool currentState = bitRead(flags, 0);
    bool prevState = bitRead(flags, 1);
    bool rising = currentState && !prevState;

    // Reset transient flags
    bitWrite(flags, 3, rising);
    bitWrite(flags, 4, !currentState && prevState);
    bitWrite(flags, 5, 0); // DoublePress
    bitWrite(flags, 7, 0); // Clicked

    // 2. Click & Double Click Logic
    if (rising)
    {
        pressStartTime = now;
        if (waitingForDoubleClick && (now - lastClickTime <= doubleClickTime))
        {
            bitWrite(flags, 5, 1); // Double Press Detected
            waitingForDoubleClick = false;
        }
        else
        {
            lastClickTime = now;
            waitingForDoubleClick = true;
        }
    }

    // 3. Delayed Single Click
    if (waitingForDoubleClick && (now - lastClickTime > doubleClickTime))
    {
        if (!currentState)
            bitWrite(flags, 7, 1); // Only fire if released
        waitingForDoubleClick = false;
    }

    // 4. Hold Logic
    if (currentState)
    {
        if (now - pressStartTime > holdTime)
        {
            bitWrite(flags, 6, 1);
            waitingForDoubleClick = false; // Cancel any pending click
        }
    }
    else
    {
        bitWrite(flags, 6, 0);
    }

    bitWrite(flags, 1, currentState);
}

// Getters
bool ButtonBase::state() { return bitRead(flags, 0); }
bool ButtonBase::risingEdge() { return bitRead(flags, 3); }
bool ButtonBase::fallingEdge() { return bitRead(flags, 4); }
bool ButtonBase::doublePress() { return bitRead(flags, 5); }
bool ButtonBase::hold() { return bitRead(flags, 6); }
bool ButtonBase::clicked() { return bitRead(flags, 7); }