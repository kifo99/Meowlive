#include "main.h"

void setup()
{
  Serial.begin(115200);
  buttons_init();
  bt_init();
  display_init();
}

void loop()
{
  buttons_update();
  static unsigned long lastDraw = 0;
  static unsigned long bootMs = millis();
  if (millis() - lastDraw < 200)
    return;
  lastDraw = millis();

  if (!bt_has_started())
  {
    if (millis() - bootMs < 2000)
    {
      display_show_message("Welcome");
    }
    else
    {
      display_show_message("Hold PLAY", "to scan");
    }
    return;
  }

  display_show_devices();
}