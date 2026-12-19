#include "display.h"
#include "config.h"
#include "bluetooth.h"

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

void display_init()
{
  if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS))
  {
    Serial.println(F("SSD1306 allocation failed"));
    for (;;)
      ;
  }

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(BLACK);
  display.setTextWrap(false);
  display.display();
}

void display_show_devices()
{
  size_t idx = bt_focus();
  size_t total = bt_devices();
  char name[NAME_LEN];

  if (bt_is_connected())
  {
    display_show_message("Paired");
    return;
  }

  display.clearDisplay();

  if (total > 0 && bt_device_name(idx, name, sizeof(name)))
  {
    // draw device
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(0, 0);
    display.print(idx + 1);
    display.print("/");
    display.print(total);

    display.fillRect(0, 16, SCREEN_WIDTH, 16, SSD1306_WHITE);

    display.setTextColor(SSD1306_BLACK);

    display.setCursor(4, 20);
    display.print(name);
  }
  else
  {
    // draw scanning...

    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(0, 24);
    display.print("Scanning...");
  }

  display.display();
}

void display_show_message(const char *line1, const char *line2)
{
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 20);
  display.print(line1);
  if (line2)
  {
    display.setCursor(0, 36);
    display.print(line2);
  }
  display.display();
}