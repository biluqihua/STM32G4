#ifndef __BOARD_CONFIG_H
#define __BOARD_CONFIG_H

#include "main.h"

#define WIFI_SSID                         "aaa"
#define WIFI_PASSWORD                     "666555444"
#define BAFA_TOPIC                        "6pPVhIf9v004"
#define BAFA_UID                          "b6e44f1e20cb477284be09f9df80fb74"
#define BAFA_HOST                         "bemfa.com"
#define BAFA_PORT                         8344U

#define DHT11_GPIO_PORT                   GPIOA
#define DHT11_GPIO_PIN                    GPIO_PIN_6

#define BUZZER_GPIO_PORT                  GPIOA
#define BUZZER_GPIO_PIN                   GPIO_PIN_7
#define BUZZER_ACTIVE_LEVEL               GPIO_PIN_RESET

#define ESP_USART                         USART2
#define ESP_UART_GPIO_PORT                GPIOA
#define ESP_UART_TX_PIN                   GPIO_PIN_2
#define ESP_UART_RX_PIN                   GPIO_PIN_3
#define ESP_UART_AF                       GPIO_AF7_USART2
#define ESP_UART_BAUDRATE                 115200U

#define TEMP_LOW_DEFAULT_C                0
#define TEMP_HIGH_DEFAULT_C               30
#define HUMI_LOW_DEFAULT_PERCENT          20
#define HUMI_HIGH_DEFAULT_PERCENT         80
#define TEMP_LIMIT_MIN_C                  0
#define TEMP_LIMIT_MAX_C                  80
#define HUMI_LIMIT_MIN_PERCENT            0
#define HUMI_LIMIT_MAX_PERCENT            100

#define DHT11_SAMPLE_INTERVAL_MS          2000U
#define BAFA_UPLOAD_INTERVAL_MS           5000U
#define ESP_RECONNECT_INTERVAL_MS         8000U
#define LCD_TEXT_COLUMNS                  20U

#define KEY_B1_GPIO_PORT                  GPIOB
#define KEY_B1_GPIO_PIN                   GPIO_PIN_0
#define KEY_B2_GPIO_PORT                  GPIOB
#define KEY_B2_GPIO_PIN                   GPIO_PIN_1
#define KEY_B3_GPIO_PORT                  GPIOB
#define KEY_B3_GPIO_PIN                   GPIO_PIN_2
#define KEY_B4_GPIO_PORT                  GPIOA
#define KEY_B4_GPIO_PIN                   GPIO_PIN_0
#define KEY_ACTIVE_STATE                  GPIO_PIN_RESET
#define KEY_DEBOUNCE_MS                   30U
#define KEY_POLL_INTERVAL_MS              10U

#endif
