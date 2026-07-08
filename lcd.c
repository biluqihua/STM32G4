#include "esp8266_bafa.h"
#include "board_config.h"
#include <stdio.h>
#include <string.h>

static void UART2_Init(uint32_t baudrate);
static void UART2_Send_Char(char ch);
static void UART2_Send_String(const char *text);
static int UART2_Read_Char(void);
static void ESP8266_Drain_Rx(uint32_t timeout_ms);
static uint8_t Pattern_Match_Update(char ch, const char *pattern, size_t *matched);
static uint8_t ESP8266_Wait_For_Any(const char *pattern1, const char *pattern2, const char *pattern3, uint32_t timeout_ms);
static uint8_t ESP8266_Send_Command(const char *command, const char *ok1, const char *ok2, uint32_t timeout_ms);
static uint8_t ESP8266_Connect_TCP(void);
static uint8_t ESP8266_Send_TCP_Payload(const char *payload);

void ESP8266_BafaUartInit(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  __HAL_RCC_GPIOA_CLK_ENABLE();

  GPIO_InitStruct.Pin = ESP_UART_TX_PIN | ESP_UART_RX_PIN;
  GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
  GPIO_InitStruct.Alternate = ESP_UART_AF;
  HAL_GPIO_Init(ESP_UART_GPIO_PORT, &GPIO_InitStruct);

  UART2_Init(ESP_UART_BAUDRATE);
}

uint8_t ESP8266_BafaInit(void)
{
  char command[96];
  uint8_t index;
  uint8_t at_ok = 0U;

  for (index = 0U; index < 5U; index++)
  {
    if (ESP8266_Send_Command("AT\r\n", "OK", NULL, 1000U))
    {
      at_ok = 1U;
      break;
    }
    HAL_Delay(500U);
  }
  if (!at_ok)
  {
    return 0U;
  }

  (void)ESP8266_Send_Command("ATE0\r\n", "OK", NULL, 1000U);
  if (!ESP8266_Send_Command("AT+CWMODE=1\r\n", "OK", NULL, 1500U))
  {
    return 0U;
  }

  (void)snprintf(command, sizeof(command), "AT+CWJAP=\"%s\",\"%s\"\r\n", WIFI_SSID, WIFI_PASSWORD);
  if (!ESP8266_Send_Command(command, "OK", NULL, 20000U))
  {
    return 0U;
  }

  (void)ESP8266_Send_Command("AT+CIPMUX=0\r\n", "OK", NULL, 1500U);
  (void)ESP8266_Send_Command("AT+CIPMODE=0\r\n", "OK", NULL, 1500U);
  return ESP8266_Connect_TCP();
}

uint8_t Bafa_Publish(uint8_t dht_ok, const DHT11_Data_t *data, uint8_t alarm)
{
  char msg[48];
  char payload[180];

  if (dht_ok && (data != NULL))
  {
    (void)snprintf(msg, sizeof(msg), "#%u#%u#%s#", data->temperature, data->humidity,
                   alarm ? "ALARM" : "OK");
  }
  else
  {
    (void)snprintf(msg, sizeof(msg), "#--#--#DHT_ERR#");
  }

  (void)snprintf(payload, sizeof(payload), "cmd=2&uid=%s&topic=%s&msg=%s\r\n",
                 BAFA_UID, BAFA_TOPIC, msg);

  if (ESP8266_Send_TCP_Payload(payload))
  {
    return 1U;
  }
  if (!ESP8266_Connect_TCP())
  {
    return 0U;
  }
  return ESP8266_Send_TCP_Payload(payload);
}

static void UART2_Init(uint32_t baudrate)
{
  uint32_t pclk;

  __HAL_RCC_USART2_CLK_ENABLE();
  ESP_USART->CR1 = 0U;
  ESP_USART->CR2 = 0U;
  ESP_USART->CR3 = 0U;
  pclk = HAL_RCC_GetPCLK1Freq();
  ESP_USART->BRR = (pclk + (baudrate / 2U)) / baudrate;
  ESP_USART->ICR = 0xFFFFFFFFU;
  ESP_USART->CR1 = USART_CR1_TE | USART_CR1_RE | USART_CR1_UE;
}

static void UART2_Send_Char(char ch)
{
  while ((ESP_USART->ISR & USART_ISR_TXE_TXFNF) == 0U)
  {
  }
  ESP_USART->TDR = (uint8_t)ch;
}

static void UART2_Send_String(const char *text)
{
  while (*text != '\0')
  {
    UART2_Send_Char(*text);
    text++;
  }
}

static int UART2_Read_Char(void)
{
  uint32_t isr = ESP_USART->ISR;

  if ((isr & (USART_ISR_ORE | USART_ISR_FE | USART_ISR_NE | USART_ISR_PE)) != 0U)
  {
    ESP_USART->ICR = USART_ICR_ORECF | USART_ICR_FECF | USART_ICR_NECF | USART_ICR_PECF;
  }

  if ((ESP_USART->ISR & USART_ISR_RXNE_RXFNE) != 0U)
  {
    return (int)(ESP_USART->RDR & 0xFFU);
  }
  return -1;
}

static void ESP8266_Drain_Rx(uint32_t timeout_ms)
{
  uint32_t start = HAL_GetTick();

  while ((HAL_GetTick() - start) < timeout_ms)
  {
    if (UART2_Read_Char() >= 0)
    {
      start = HAL_GetTick();
    }
  }
}

static uint8_t Pattern_Match_Update(char ch, const char *pattern, size_t *matched)
{
  if ((pattern == NULL) || (pattern[0] == '\0'))
  {
    return 0U;
  }

  if (ch == pattern[*matched])
  {
    (*matched)++;
    if (pattern[*matched] == '\0')
    {
      *matched = 0U;
      return 1U;
    }
  }
  else
  {
    *matched = (ch == pattern[0]) ? 1U : 0U;
  }
  return 0U;
}

static uint8_t ESP8266_Wait_For_Any(const char *pattern1, const char *pattern2, const char *pattern3, uint32_t timeout_ms)
{
  size_t matched1 = 0U;
  size_t matched2 = 0U;
  size_t matched3 = 0U;
  uint32_t start = HAL_GetTick();
  int ch;

  while ((HAL_GetTick() - start) < timeout_ms)
  {
    ch = UART2_Read_Char();
    if (ch >= 0)
    {
      if (Pattern_Match_Update((char)ch, pattern1, &matched1))
      {
        return 1U;
      }
      if (Pattern_Match_Update((char)ch, pattern2, &matched2))
      {
        return 2U;
      }
      if (Pattern_Match_Update((char)ch, pattern3, &matched3))
      {
        return 3U;
      }
    }
  }
  return 0U;
}

static uint8_t ESP8266_Send_Command(const char *command, const char *ok1, const char *ok2, uint32_t timeout_ms)
{
  uint8_t result;

  ESP8266_Drain_Rx(20U);
  UART2_Send_String(command);
  result = ESP8266_Wait_For_Any(ok1, ok2, "ERROR", timeout_ms);
  return ((result == 1U) || (result == 2U)) ? 1U : 0U;
}

static uint8_t ESP8266_Connect_TCP(void)
{
  char command[80];

  (void)ESP8266_Send_Command("AT+CIPCLOSE\r\n", "OK", "ERROR", 1200U);
  (void)snprintf(command, sizeof(command), "AT+CIPSTART=\"TCP\",\"%s\",%u\r\n", BAFA_HOST, BAFA_PORT);
  return ESP8266_Send_Command(command, "OK", "ALREADY", 8000U);
}

static uint8_t ESP8266_Send_TCP_Payload(const char *payload)
{
  char command[32];
  uint8_t result;

  (void)snprintf(command, sizeof(command), "AT+CIPSEND=%u\r\n", (unsigned int)strlen(payload));
  if (!ESP8266_Send_Command(command, ">", NULL, 5000U))
  {
    return 0U;
  }

  UART2_Send_String(payload);
  result = ESP8266_Wait_For_Any("cmd=2&res=1", "SEND OK", "ERROR", 5000U);
  if (result == 2U)
  {
    (void)ESP8266_Wait_For_Any("cmd=2&res=1", NULL, "ERROR", 1000U);
    return 1U;
  }
  return (result == 1U) ? 1U : 0U;
}
