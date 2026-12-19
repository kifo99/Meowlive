#pragma once

#include <Arduino.h>
#include "OneButton.h"
#include "pins.h"

enum ButtonId : uint8_t
{
  BTN_PLAY,
  BTN_NEXT,
  BTN_PREV,
  BTN_VOL_UP,
  BTN_VOL_DOWN,
  BTN_COUNT
};

enum ButtonEvent : uint8_t
{
  EVENT_CLICK,
  EVENT_LONG_PRESS,
  EVENT_COUNT
};

using ButtonHandler = void (*)();

void buttons_init();
void buttons_update();
void buttons_on(ButtonId id, ButtonEvent evt, ButtonHandler fn);