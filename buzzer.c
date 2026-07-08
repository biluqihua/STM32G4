#include "alarm_limits.h"
#include "board_config.h"

static int16_t g_temp_low_c;
static int16_t g_temp_high_c;
static int16_t g_humi_low_percent;
static int16_t g_humi_high_percent;
static LimitItem_t g_selected_limit;
static uint8_t g_show_settings;

void AlarmLimits_Init(void)
{
  g_temp_low_c = TEMP_LOW_DEFAULT_C;
  g_temp_high_c = TEMP_HIGH_DEFAULT_C;
  g_humi_low_percent = HUMI_LOW_DEFAULT_PERCENT;
  g_humi_high_percent = HUMI_HIGH_DEFAULT_PERCENT;
  g_selected_limit = LIMIT_TEMP_HIGH;
  g_show_settings = 0U;
}

void AlarmLimits_SelectNext(void)
{
  g_selected_limit = (LimitItem_t)(((uint8_t)g_selected_limit + 1U) % (uint8_t)LIMIT_COUNT);
}

void AlarmLimits_Adjust(int8_t delta)
{
  switch (g_selected_limit)
  {
    case LIMIT_TEMP_LOW:
      g_temp_low_c += delta;
      if (g_temp_low_c < TEMP_LIMIT_MIN_C)
      {
        g_temp_low_c = TEMP_LIMIT_MIN_C;
      }
      if (g_temp_low_c >= g_temp_high_c)
      {
        g_temp_low_c = g_temp_high_c - 1;
      }
      break;

    case LIMIT_TEMP_HIGH:
      g_temp_high_c += delta;
      if (g_temp_high_c > TEMP_LIMIT_MAX_C)
      {
        g_temp_high_c = TEMP_LIMIT_MAX_C;
      }
      if (g_temp_high_c <= g_temp_low_c)
      {
        g_temp_high_c = g_temp_low_c + 1;
      }
      break;

    case LIMIT_HUMI_LOW:
      g_humi_low_percent += delta;
      if (g_humi_low_percent < HUMI_LIMIT_MIN_PERCENT)
      {
        g_humi_low_percent = HUMI_LIMIT_MIN_PERCENT;
      }
      if (g_humi_low_percent >= g_humi_high_percent)
      {
        g_humi_low_percent = g_humi_high_percent - 1;
      }
      break;

    case LIMIT_HUMI_HIGH:
      g_humi_high_percent += delta;
      if (g_humi_high_percent > HUMI_LIMIT_MAX_PERCENT)
      {
        g_humi_high_percent = HUMI_LIMIT_MAX_PERCENT;
      }
      if (g_humi_high_percent <= g_humi_low_percent)
      {
        g_humi_high_percent = g_humi_low_percent + 1;
      }
      break;

    default:
      break;
  }
}

uint8_t AlarmLimits_Check(uint8_t dht_ok, const DHT11_Data_t *data)
{
  if ((dht_ok == 0U) || (data == NULL))
  {
    return 0U;
  }

  return (uint8_t)((data->temperature <= g_temp_low_c) ||
                   (data->temperature >= g_temp_high_c) ||
                   (data->humidity <= g_humi_low_percent) ||
                   (data->humidity >= g_humi_high_percent));
}

const char *AlarmLimits_SelectedName(void)
{
  switch (g_selected_limit)
  {
    case LIMIT_TEMP_LOW:
      return "T LOW";
    case LIMIT_TEMP_HIGH:
      return "T HIGH";
    case LIMIT_HUMI_LOW:
      return "H LOW";
    case LIMIT_HUMI_HIGH:
      return "H HIGH";
    default:
      return "UNKNOWN";
  }
}

LimitItem_t AlarmLimits_SelectedItem(void)
{
  return g_selected_limit;
}

uint8_t AlarmLimits_SettingsVisible(void)
{
  return g_show_settings;
}

void AlarmLimits_SetSettingsVisible(uint8_t visible)
{
  g_show_settings = visible ? 1U : 0U;
}

void AlarmLimits_TogglePage(void)
{
  g_show_settings = (uint8_t)!g_show_settings;
}

int16_t AlarmLimits_TempLow(void)
{
  return g_temp_low_c;
}

int16_t AlarmLimits_TempHigh(void)
{
  return g_temp_high_c;
}

int16_t AlarmLimits_HumiLow(void)
{
  return g_humi_low_percent;
}

int16_t AlarmLimits_HumiHigh(void)
{
  return g_humi_high_percent;
}
