#ifndef __ALARM_LIMITS_H
#define __ALARM_LIMITS_H

#include "dht11.h"

typedef enum
{
  LIMIT_TEMP_LOW = 0,
  LIMIT_TEMP_HIGH,
  LIMIT_HUMI_LOW,
  LIMIT_HUMI_HIGH,
  LIMIT_COUNT
} LimitItem_t;

void AlarmLimits_Init(void);
void AlarmLimits_SelectNext(void);
void AlarmLimits_Adjust(int8_t delta);
uint8_t AlarmLimits_Check(uint8_t dht_ok, const DHT11_Data_t *data);
const char *AlarmLimits_SelectedName(void);

LimitItem_t AlarmLimits_SelectedItem(void);
uint8_t AlarmLimits_SettingsVisible(void);
void AlarmLimits_SetSettingsVisible(uint8_t visible);
void AlarmLimits_TogglePage(void);

int16_t AlarmLimits_TempLow(void);
int16_t AlarmLimits_TempHigh(void);
int16_t AlarmLimits_HumiLow(void);
int16_t AlarmLimits_HumiHigh(void);

#endif
