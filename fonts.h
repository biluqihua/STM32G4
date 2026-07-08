#ifndef __DHT11_H
#define __DHT11_H

#include "main.h"

typedef struct
{
  uint8_t temperature;
  uint8_t humidity;
} DHT11_Data_t;

void DHT11_Init(void);
uint8_t DHT11_Read(DHT11_Data_t *data);

#endif
