#include "bluetooth.h"
#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"
#include "config.h"

static BluetoothA2DPSource a2dp_source;

static char names[MAX_DEVICES][NAME_LEN];
static char target[NAME_LEN] = "";
static volatile size_t count = 0;
static volatile size_t focus = 0;
static volatile bool bt_started = false;
static SemaphoreHandle_t bt_lock = nullptr;

static bool bt_take_lock()
{
  return bt_lock != nullptr && xSemaphoreTake(bt_lock, portMAX_DELAY) == pdTRUE;
}

static void bt_give_lock()
{
  if (bt_lock != nullptr)
    xSemaphoreGive(bt_lock);
}

static bool on_found(const char *ssid, esp_bd_addr_t address, int rssi)
{
  if (!ssid || !ssid[0])
    return false;

  Serial.print("found: ");
  Serial.println(ssid);

  bool known = false;
  if (!bt_take_lock())
    return false;

  for (size_t i = 0; i < count; i++)
  {
    if (strcmp(names[i], ssid) == 0)
    {
      known = true;
      break;
    }
  }

  if (!known && count < MAX_DEVICES)
  {
    strncpy(names[count], ssid, NAME_LEN - 1);
    names[count][NAME_LEN - 1] = 0;
    count = count + 1;
  }

  bool connect = target[0] != 0 && strcmp(ssid, target) == 0;
  if (connect)
    Serial.println("match -> connect");
  bt_give_lock();
  return connect;
}

static int32_t get_audio(Frame *frame, int32_t n)
{
  for (int32_t i = 0; i < n; i++)
  {
    frame[i].channel1 = 0;
    frame[i].channel2 = 0;
  }
  return n;
}

static void on_select()
{
  Serial.println("select");
  bt_connect(bt_focus());
}

static void on_next()
{
  if (!bt_take_lock())
    return;

  if (count == 0 || focus >= count - 1)
  {
    bt_give_lock();
    return;
  }
  focus = focus + 1;
  bt_give_lock();
}

static void on_prev()
{
  if (!bt_take_lock())
    return;
  if (focus == 0)
  {
    bt_give_lock();
    return;
  }

  focus = focus - 1;
  bt_give_lock();
}

static void on_sync()
{
  if (bt_started)
    a2dp_source.end();

  if (bt_take_lock())
  {
    count = 0;
    target[0] = '\0';
    focus = 0;
    bt_give_lock();
  }

  a2dp_source.start();
  bt_started = true;
}

void bt_init()
{
  if (bt_lock == nullptr)
    bt_lock = xSemaphoreCreateMutex();

  buttons_on(BTN_PLAY, EVENT_CLICK, on_select);
  buttons_on(BTN_NEXT, EVENT_CLICK, on_next);
  buttons_on(BTN_PREV, EVENT_CLICK, on_prev);
  buttons_on(BTN_PLAY, EVENT_LONG_PRESS, on_sync);

  a2dp_source.set_ssid_callback(on_found);
  a2dp_source.set_data_callback_in_frames(get_audio);
  a2dp_source.set_volume(30);
}

size_t bt_devices()
{
  size_t n = count;
  return n;
}

size_t bt_focus()
{
  size_t f = focus;
  return f;
}

bool bt_device_name(size_t i, char *out, size_t out_len)
{
  if (!out || out_len == 0)
    return false;

  out[0] = '\0';

  if (!bt_take_lock())
    return false;

  bool ok = i < count;
  if (ok)
  {
    strncpy(out, names[i], out_len - 1);
    out[out_len - 1] = '\0';
  }

  bt_give_lock();
  return ok;
}

void bt_connect(size_t i)
{
  if (!bt_take_lock())
    return;

  if (i < count)
  {
    strncpy(target, names[i], NAME_LEN - 1);
    target[NAME_LEN - 1] = '\0';
    Serial.print("target=");
    Serial.println(target);
  }

  bt_give_lock();
}

bool bt_has_started()
{
  bool started = bt_started;
  return started;
}

bool bt_is_connected()
{
  bool isConnected = a2dp_source.is_connected();
  return isConnected;
}