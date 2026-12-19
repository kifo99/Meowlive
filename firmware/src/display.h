#pragma once

#include <Arduino.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

void display_init();
void display_show_devices();
void display_show_message(const char *line1, const char *line2 = nullptr);