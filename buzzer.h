#ifndef __APP_DISPLAY_H
#define __APP_DISPLAY_H

#include "dht11.h"

void AppDisplay_Init(void);
void AppDisplay_Clear(void);
void AppDisplay_ShowFrame(void);
void AppDisplay_ShowWifiSetup(void);
void AppDisplay_ShowWifiResult(uint8_t ok);
void AppDisplay_ShowWifiRetry(void);
void AppDisplay_ShowStatus(uint8_t dht_ok, const DHT11_Data_t *data, uint8_t alarm, uint8_t net_ok);

#endif
