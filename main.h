#ifndef __KEYS_H
#define __KEYS_H

#include "main.h"

#define KEY_B1_EVENT                      0x01U
#define KEY_B2_EVENT                      0x02U
#define KEY_B3_EVENT                      0x04U
#define KEY_B4_EVENT                      0x08U

void Keys_Init(void);
uint8_t Keys_Process(void);

#endif
