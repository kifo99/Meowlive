#pragma once

#include <Arduino.h>
#include <BluetoothA2DPSource.h>
#include "buttons.h"

#define c3_frequency 130.81

void bt_init();
size_t bt_devices();
bool bt_device_name(size_t i, char *out, size_t out_len);
void bt_connect(size_t i);
size_t bt_focus();
bool bt_has_started();
bool bt_is_connected();