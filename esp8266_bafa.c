#include "app_display.h"
#include "alarm_limits.h"
#include "board_config.h"
#include "lcd.h"
#include <stdio.h>

static void Display_Padded_Line(uint8_t line, const char *text, uint16_t text_color, uint16_t back_color);

void AppDisplay_Init(void)
{
  LCD_Init();
  LCD_Clear(Blue);
  LCD_SetBackColor(Blue);
  LCD_SetTextColor(White);
  LCD_DisplayStringLine(Line4, (uint8_t *)"   LCD DRIVER OK   ");
  HAL_Delay(800U);
}

void AppDisplay_Clear(void)
{
  LCD_Clear(Blue);
}

void AppDisplay_ShowFrame(void)
{
  Display_Padded_Line(Line0, " TEMP HUM ALARM", Yellow, Blue);
  Display_Padded_Line(Line1, " BAFA CLOUD MONITOR", White, Blue);
  Display_Padded_Line(Line8, " B1SEL B2+ B3-", White, Blue);
  Display_Padded_Line(Line9, " B4 PAGE", White, Blue);
}

void AppDisplay_ShowWifiSetup(void)
{
  Display_Padded_Line(Line4, " WIFI SETUP", White, Blue);
}

void AppDisplay_ShowWifiResult(uint8_t ok)
{
  Display_Padded_Line(Line4, ok ? " WIFI READY" : " WIFI ERROR", White, ok ? Blue : Magenta);
}

void AppDisplay_ShowWifiRetry(void)
{
  Display_Padded_Line(Line8, " WIFI RETRY", White, Magenta);
}

void AppDisplay_ShowStatus(uint8_t dht_ok, const DHT11_Data_t *data, uint8_t alarm, uint8_t net_ok)
{
  char line[32];
  LimitItem_t selected;

  if (AlarmLimits_SettingsVisible())
  {
    selected = AlarmLimits_SelectedItem();
    Display_Padded_Line(Line0, " LIMIT SETTINGS", Yellow, Blue);
    (void)snprintf(line, sizeof(line), " %cT LOW :%3d C",
                   (selected == LIMIT_TEMP_LOW) ? '>' : ' ', AlarmLimits_TempLow());
    Display_Padded_Line(Line1, line, White, Blue);
    (void)snprintf(line, sizeof(line), " %cT HIGH:%3d C",
                   (selected == LIMIT_TEMP_HIGH) ? '>' : ' ', AlarmLimits_TempHigh());
    Display_Padded_Line(Line2, line, White, Blue);
    (void)snprintf(line, sizeof(line), " %cH LOW :%3d %%",
                   (selected == LIMIT_HUMI_LOW) ? '>' : ' ', AlarmLimits_HumiLow());
    Display_Padded_Line(Line3, line, White, Blue);
    (void)snprintf(line, sizeof(line), " %cH HIGH:%3d %%",
                   (selected == LIMIT_HUMI_HIGH) ? '>' : ' ', AlarmLimits_HumiHigh());
    Display_Padded_Line(Line4, line, White, Blue);
    (void)snprintf(line, sizeof(line), " EDIT:%s", AlarmLimits_SelectedName());
    Display_Padded_Line(Line5, line, White, Blue);
    Display_Padded_Line(Line6, alarm ? " ALARM:ON" : " ALARM:OFF",
                        White, alarm ? Red : Green);
    Display_Padded_Line(Line7, net_ok ? " WIFI:OK  BAFA:OK" : " WIFI/BAFA:ERROR",
                        White, net_ok ? Blue : Magenta);
    Display_Padded_Line(Line8, " B1SEL B2+ B3-", White, Blue);
    Display_Padded_Line(Line9, " B4 MAIN", White, Blue);
    return;
  }

  Display_Padded_Line(Line0, " TEMP HUM ALARM", Yellow, Blue);
  Display_Padded_Line(Line1, " BAFA CLOUD MONITOR", White, Blue);

  if (dht_ok && (data != NULL))
  {
    (void)snprintf(line, sizeof(line), " TEMP:%3u C", data->temperature);
    Display_Padded_Line(Line2, line, White, Blue);
    (void)snprintf(line, sizeof(line), " HUMI:%3u %%", data->humidity);
    Display_Padded_Line(Line3, line, White, Blue);
  }
  else
  {
    Display_Padded_Line(Line2, " TEMP: -- C", White, Blue);
    Display_Padded_Line(Line3, " HUMI: -- %", White, Blue);
  }

  (void)snprintf(line, sizeof(line), " T:%3d-%3d C", AlarmLimits_TempLow(), AlarmLimits_TempHigh());
  Display_Padded_Line(Line4, line, White, Blue);

  Display_Padded_Line(Line5, alarm ? " ALARM:ON" : " ALARM:OFF", White, alarm ? Red : Green);

  if (dht_ok)
  {
    Display_Padded_Line(Line6, " SENSOR:DHT11 OK", White, Blue);
  }
  else
  {
    Display_Padded_Line(Line6, " SENSOR:DHT ERROR", White, Magenta);
  }

  (void)snprintf(line, sizeof(line), " H:%3d-%3d %%", AlarmLimits_HumiLow(), AlarmLimits_HumiHigh());
  Display_Padded_Line(Line7, line, White, Blue);
  Display_Padded_Line(Line8, net_ok ? " WIFI:OK  BAFA:OK" : " WIFI/BAFA:ERROR",
                      White, net_ok ? Blue : Magenta);
  Display_Padded_Line(Line9, " B1SEL B2+ B3-", White, Blue);
}

static void Display_Padded_Line(uint8_t line, const char *text, uint16_t text_color, uint16_t back_color)
{
  char buffer[LCD_TEXT_COLUMNS + 1U];
  uint32_t index = 0U;

  while ((index < LCD_TEXT_COLUMNS) && (text[index] != '\0'))
  {
    buffer[index] = text[index];
    index++;
  }
  while (index < LCD_TEXT_COLUMNS)
  {
    buffer[index] = ' ';
    index++;
  }
  buffer[LCD_TEXT_COLUMNS] = '\0';

  LCD_SetTextColor(text_color);
  LCD_SetBackColor(back_color);
  LCD_DisplayStringLine(line, (uint8_t *)buffer);
}
