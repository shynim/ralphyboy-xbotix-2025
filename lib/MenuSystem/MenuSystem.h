#ifndef MENUSYSTEM_H
#define MENUSYSTEM_H

#include <Arduino.h>
#include <U8g2lib.h>
#include "Button.h"

enum ItemType
{
    TYPE_SUBMENU,
    TYPE_ACTION,
    TYPE_ADJUST,
    TYPE_RUN_TASK
};

typedef void (*MenuCallback)(int);

struct MenuItem
{
    String name;
    ItemType type;
    MenuItem *parent;
    MenuItem *child;
    MenuItem *next;
    MenuItem *prev;
    MenuCallback callback;
    int id;

    MenuItem(String n, ItemType t, int i = 0, MenuCallback cb = nullptr)
        : name(n), type(t), parent(nullptr), child(nullptr), next(nullptr), prev(nullptr), callback(cb), id(i) {}
};

class MenuSystem
{
private:
    U8G2_SH1107_PIMORONI_128X128_1_HW_I2C *display;
    MenuItem *root;
    MenuItem *currentItem;

    bool isAdjusting;
    int adjustValue;
    unsigned long lastAdjustTime;

    bool isCountingDown;
    unsigned long countdownStart;
    String activeTaskName;

    void drawList();
    void drawAdjustScreen();
    void drawCountdown();

public:
    bool isActive;
    bool needsRedraw;

    MenuSystem(U8G2_SH1107_PIMORONI_128X128_1_HW_I2C *u8g2);

    void init();
    MenuItem *addRoot(String name);
    MenuItem *addItem(MenuItem *parent, String name, ItemType type, int id = 0, MenuCallback cb = nullptr);

    void update(ButtonBase &btnUp, ButtonBase &btnDown, ButtonBase &btnOk);
    void render();
};

#endif