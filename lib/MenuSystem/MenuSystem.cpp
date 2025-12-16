#include "MenuSystem.h"

// Constants for layout
const int HEADER_HEIGHT = 18;
const int ROW_HEIGHT = 22; // Fits 5 items perfectly (18 + 22*5 = 128px)

MenuSystem::MenuSystem(U8G2_SH1107_PIMORONI_128X128_1_HW_I2C *u8g2)
    : display(u8g2), root(nullptr), currentItem(nullptr),
      isAdjusting(false), adjustValue(0), lastAdjustTime(0),
      isCountingDown(false), isActive(true), needsRedraw(true) {}

MenuItem *MenuSystem::addRoot(String name)
{
    root = new MenuItem(name, TYPE_SUBMENU);
    return root;
}

void MenuSystem::init()
{
    if (root && root->child)
        currentItem = root->child;
    else
        currentItem = root;
    needsRedraw = true;
}

MenuItem *MenuSystem::addItem(MenuItem *parent, String name, ItemType type, int id, MenuCallback cb)
{
    MenuItem *newItem = new MenuItem(name, type, id, cb);
    newItem->parent = parent;

    if (parent->child == nullptr)
    {
        parent->child = newItem;
    }
    else
    {
        MenuItem *temp = parent->child;
        while (temp->next != nullptr)
            temp = temp->next;
        temp->next = newItem;
        newItem->prev = temp;
    }
    return newItem;
}
void MenuSystem::update(ButtonBase &btnUp, ButtonBase &btnDown, ButtonBase &btnOk)
{
    if (!isActive)
        return;

    // --- 1. COUNTDOWN ---
    if (isCountingDown)
    {
        if (btnOk.clicked())
        {
            isCountingDown = false;
            needsRedraw = true;
        }

        long elapsed = (millis() - countdownStart) / 1000;
        static long lastElapsed = -1;
        if (elapsed != lastElapsed)
        {
            lastElapsed = elapsed;
            needsRedraw = true;
        }

        if (elapsed >= 3)
            isActive = false;
        return;
    }

    // --- 2. CONTROL (ADJUST) SCREEN ---
    if (isAdjusting)
    {
        unsigned long now = millis();
        bool changed = false;

        // UP
        if (btnUp.clicked())
        {
            adjustValue += 1;
            changed = true;
        }
        else if (btnUp.hold() && (now - lastAdjustTime > 200))
        {
            adjustValue += 5;
            lastAdjustTime = now;
            changed = true;
        }

        // DOWN
        if (btnDown.clicked())
        {
            adjustValue -= 1;
            changed = true;
        }
        else if (btnDown.hold() && (now - lastAdjustTime > 200))
        {
            adjustValue -= 5;
            lastAdjustTime = now;
            changed = true;
        }

        // RESET (Hold OK)
        if (btnOk.hold())
        {
            if (adjustValue != 0)
            { // Only update if not already 0
                adjustValue = 0;
                needsRedraw = true;
            }
        }

        if (changed)
            needsRedraw = true;

        // BACK (Double Click)
        if (btnOk.doublePress())
        {
            isAdjusting = false;
            needsRedraw = true;
        }
        // SET (Single Click)
        // Note: Hold logic in ButtonBase prevents single click from firing on release of a hold
        else if (btnOk.clicked())
        {
            if (currentItem->callback)
                currentItem->callback(adjustValue);
        }
        return;
    }

    // --- 3. NAVIGATION ---

    if (btnOk.doublePress())
    {
        if (currentItem->parent != nullptr && currentItem->parent != root)
        {
            currentItem = currentItem->parent;
            needsRedraw = true;
        }
    }
    else if (btnOk.clicked())
    {
        if (currentItem->type == TYPE_SUBMENU && currentItem->child != nullptr)
        {
            currentItem = currentItem->child;
            needsRedraw = true;
        }
        else if (currentItem->type == TYPE_ACTION)
        {
            if (currentItem->callback)
                currentItem->callback(currentItem->id);
        }
        else if (currentItem->type == TYPE_ADJUST)
        {
            isAdjusting = true;
            adjustValue = 0;
            needsRedraw = true;
        }
        else if (currentItem->type == TYPE_RUN_TASK)
        {
            isCountingDown = true;
            countdownStart = millis();
            activeTaskName = currentItem->name;
            if (currentItem->callback)
                currentItem->callback(currentItem->id);
            needsRedraw = true;
        }
    }

    if (btnUp.clicked())
    {
        if (currentItem->prev)
            currentItem = currentItem->prev;
        else
        {
            MenuItem *t = currentItem;
            while (t->next)
                t = t->next;
            currentItem = t;
        }
        needsRedraw = true;
    }

    if (btnDown.clicked())
    {
        if (currentItem->next)
            currentItem = currentItem->next;
        else
        {
            MenuItem *t = currentItem;
            while (t->prev)
                t = t->prev;
            currentItem = t;
        }
        needsRedraw = true;
    }
}

void MenuSystem::render()
{
    if (!needsRedraw)
        return;

    display->firstPage();
    do
    {
        // Fonts are set inside specific draw functions
        if (isCountingDown)
            drawCountdown();
        else if (isAdjusting)
            drawAdjustScreen();
        else
            drawList();

    } while (display->nextPage());

    needsRedraw = false;
}

void MenuSystem::drawCountdown()
{
    display->setFont(u8g2_font_ncenB10_tr);
    display->setCursor(5, 20);
    display->print("Starting:");
    display->setCursor(5, 40);
    display->print(activeTaskName);
    display->setFont(u8g2_font_logisoso32_tn);
    long remaining = 3 - ((millis() - countdownStart) / 1000);
    display->setCursor(50, 90);
    display->print(remaining);
}

void MenuSystem::drawAdjustScreen()
{
    display->setFont(u8g2_font_ncenB10_tr);
    display->setCursor(5, 20);
    display->print(currentItem->name);
    display->drawHLine(0, 25, 128);

    display->setCursor(10, 50);
    display->print("Value: ");
    display->setFont(u8g2_font_ncenB18_tr); // Big font for number
    display->setCursor(10, 80);
    display->print(adjustValue);

    display->setFont(u8g2_font_6x10_tr); // Small font for help text
    display->setCursor(5, 110);
    display->print("UP/DWN: +/- 1 (Hold 5)");
    display->setCursor(5, 120);
    display->print("OK: Set   DBL: Back");
}

void MenuSystem::drawList()
{
    // --- Header ---
    // NO drawBox here (removed white background)

    display->setDrawColor(1);               // Normal Text (White)
    display->setFont(u8g2_font_ncenB12_tr); // Larger Font

    // Draw Title
    int headerTextY = HEADER_HEIGHT - 3; // Align text
    if (currentItem->parent && currentItem->parent != root)
        display->setCursor(2, headerTextY), display->print(currentItem->parent->name);
    else
        display->setCursor(2, headerTextY), display->print("Main Menu");

    // Draw Separator Line
    display->drawHLine(0, HEADER_HEIGHT - 1, 128);

    display->setFont(u8g2_font_ncenB10_tr); // Item font

    // --- 1. Find List Start & Count Items ---
    MenuItem *listHead = currentItem;
    while (listHead->prev != nullptr)
        listHead = listHead->prev;

    int totalItems = 0;
    int currentIndex = 0;
    MenuItem *temp = listHead;
    while (temp != nullptr)
    {
        if (temp == currentItem)
            currentIndex = totalItems;
        totalItems++;
        temp = temp->next;
    }

    // --- 2. Calculate View Window ---
    int startIndex = 0;

    if (totalItems <= 5)
    {
        startIndex = 0;
    }
    else
    {
        startIndex = currentIndex - 2;
        if (startIndex < 0)
            startIndex = 0;
        if (startIndex > (totalItems - 5))
            startIndex = totalItems - 5;
    }

    // --- 3. Fast Forward to Start Node ---
    MenuItem *iter = listHead;
    for (int i = 0; i < startIndex; i++)
    {
        if (iter->next)
            iter = iter->next;
    }

    // --- 4. Draw 5 Items ---
    int yStart = HEADER_HEIGHT + ROW_HEIGHT - 6; // Adjusted slightly for visual balance
    int y = yStart;
    int count = 0;

    while (iter != nullptr && count < 5)
    {

        // Selection Box (Frame)
        if (iter == currentItem)
        {
            int boxY = HEADER_HEIGHT + (count * ROW_HEIGHT);
            display->drawRFrame(0, boxY + 2, 128, ROW_HEIGHT - 2, 4);
        }

        display->setCursor(5, y);
        display->print(iter->name);

        if (iter->type == TYPE_SUBMENU)
        {
            display->drawStr(118, y, ">");
        }

        iter = iter->next;
        y += ROW_HEIGHT;
        count++;
    }
}
