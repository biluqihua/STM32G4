#ifndef __ESP8266_BAFA_H
#define __ESP8266_BAFA_H

#include "dht11.h"

void ESP8266_BafaUartInit(void);
uint8_t ESP8266_BafaInit(void);
uint8_t Bafa_Publish(uint8_t dht_ok, const DHT11_Data_t *data, uint8_t alarm);

#endif
