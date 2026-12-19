#include "buttons.h"

static const uint8_t PINS[BTN_COUNT] = {
    SELECT_BTN_PIN,
    NEXT_BTN_PIN,
    PREV_BTN_PIN,
    VOLUME_UP_BTN_PIN,
    VOLUME_DOWN_BTN_PIN,
};
static OneButton buttons[BTN_COUNT];
static ButtonHandler handlers[BTN_COUNT][EVENT_COUNT];

static void fire(void *param, ButtonEvent evt)
{

  ButtonId id = (ButtonId)(uintptr_t)param;
  if (handlers[id][evt])
    handlers[id][evt]();
}

static void on_click(void *p) { fire(p, EVENT_CLICK); }
static void on_long_press(void *p) { fire(p, EVENT_LONG_PRESS); }

void buttons_init()
{
  for (uint8_t i = 0; i < BTN_COUNT; i++)
  {
    buttons[i].setup(PINS[i], INPUT_PULLUP, true);
    buttons[i].attachClick(on_click, (void *)(uintptr_t)i);
    buttons[i].attachLongPressStart(on_long_press, (void *)(uintptr_t)i);
  }
}

void buttons_update()
{
  for (uint8_t i = 0; i < BTN_COUNT; i++)
    buttons[i].tick();
}

void buttons_on(ButtonId id, ButtonEvent evt, ButtonHandler fn)
{
  handlers[id][evt] = fn;
}