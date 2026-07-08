#include "app.h"
#include "alarm_limits.h"
#include "app_display.h"
#include "board_config.h"
#include "buzzer.h"
#include "dht11.h"
#include "esp8266_bafa.h"
#include "keys.h"

static uint8_t g_esp_ready = 0U;
static uint32_t g_last_esp_try_ms = 0U;
static uint32_t g_last_upload_ms = 0U;
static DHT11_Data_t g_last_sensor_data = {0U, 0U};
static uint8_t g_last_dht_ok = 0U;
static uint8_t g_last_alarm = 0U;

static void App_ProcessKeyEvents(uint8_t key_events);
static void App_DelayWithKeys(uint32_t delay_ms);

void App_Init(void)
{
  AppDisplay_Init();

  DHT11_Init();
  Buzzer_Init();
  Keys_Init();
  AlarmLimits_Init();

  AppDisplay_Clear();
  AppDisplay_ShowFrame();
  AppDisplay_ShowWifiSetup();

  ESP8266_BafaUartInit();
  g_esp_ready = ESP8266_BafaInit();
  g_last_esp_try_ms = HAL_GetTick();
  AppDisplay_ShowWifiResult(g_esp_ready);
  HAL_Delay(600U);
}

void App_Task(void)
{
  DHT11_Data_t sensor_data = {0U, 0U};
  uint8_t dht_ok;
  uint8_t alarm;
  uint32_t now_ms;

  App_ProcessKeyEvents(Keys_Process());

  dht_ok = DHT11_Read(&sensor_data);
  alarm = AlarmLimits_Check(dht_ok, &sensor_data);
  g_last_sensor_data = sensor_data;
  g_last_dht_ok = dht_ok;
  g_last_alarm = alarm;
  Buzzer_Set(alarm);

  now_ms = HAL_GetTick();
  if ((!g_esp_ready) && ((now_ms - g_last_esp_try_ms) >= ESP_RECONNECT_INTERVAL_MS))
  {
    AppDisplay_ShowWifiRetry();
    g_esp_ready = ESP8266_BafaInit();
    g_last_esp_try_ms = HAL_GetTick();
  }

  if (g_esp_ready && ((now_ms - g_last_upload_ms) >= BAFA_UPLOAD_INTERVAL_MS))
  {
    if (!Bafa_Publish(dht_ok, &sensor_data, alarm))
    {
      g_esp_ready = 0U;
      g_last_esp_try_ms = HAL_GetTick();
    }
    g_last_upload_ms = HAL_GetTick();
  }

  AppDisplay_ShowStatus(dht_ok, &sensor_data, alarm, g_esp_ready);
  App_DelayWithKeys(DHT11_SAMPLE_INTERVAL_MS);
}

static void App_ProcessKeyEvents(uint8_t key_events)
{
  if (key_events == 0U)
  {
    return;
  }

  if ((key_events & KEY_B1_EVENT) != 0U)
  {
    AlarmLimits_SelectNext();
    AlarmLimits_SetSettingsVisible(1U);
  }
  if ((key_events & KEY_B2_EVENT) != 0U)
  {
    AlarmLimits_Adjust(1);
    AlarmLimits_SetSettingsVisible(1U);
  }
  if ((key_events & KEY_B3_EVENT) != 0U)
  {
    AlarmLimits_Adjust(-1);
    AlarmLimits_SetSettingsVisible(1U);
  }
  if ((key_events & KEY_B4_EVENT) != 0U)
  {
    AlarmLimits_TogglePage();
  }

  g_last_alarm = AlarmLimits_Check(g_last_dht_ok, &g_last_sensor_data);
  Buzzer_Set(g_last_alarm);
  AppDisplay_ShowStatus(g_last_dht_ok, &g_last_sensor_data, g_last_alarm, g_esp_ready);
}

static void App_DelayWithKeys(uint32_t delay_ms)
{
  uint32_t start_ms = HAL_GetTick();

  while ((HAL_GetTick() - start_ms) < delay_ms)
  {
    App_ProcessKeyEvents(Keys_Process());
    HAL_Delay(KEY_POLL_INTERVAL_MS);
  }
}
