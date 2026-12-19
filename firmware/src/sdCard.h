#pragma once

#include <Arduino.h>
#include "pins.h"
#include <SD.h>
#include <SPI.h>

void sdInit();
void createPlaylist(const char *playlist);
void printDir(const char *dirname, uint8_t levels = 0);