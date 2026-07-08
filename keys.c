#include "dht11.h"
#include "board_config.h"

static uint32_t g_cycles_per_us = 1U;

static void DWT_Delay_Init(void);
static void Delay_Us(uint32_t us);
static uint8_t Wait_Pin_State(GPIO_TypeDef *port, uint16_t pin, GPIO_PinState state, uint32_t timeout_us);
static void DHT11_Set_Output(void);
static void DHT11_Set_Input(void);

void DHT11_Init(void)
{
  __HAL_RCC_GPIOA_CLK_ENABLE();
  DWT_Delay_Init();
  DHT11_Set_Output();
  HAL_GPIO_WritePin(DHT11_GPIO_PORT, DHT11_GPIO_PIN, GPIO_PIN_SET);
}

uint8_t DHT11_Read(DHT11_Data_t *data)
{
  uint8_t raw[5] = {0U, 0U, 0U, 0U, 0U};
  uint8_t byte_index;
  uint8_t bit_index;
  uint32_t high_start;
  uint32_t high_us;

  if (data == NULL)
  {
    return 0U;
  }

  DHT11_Set_Output();
  HAL_GPIO_WritePin(DHT11_GPIO_PORT, DHT11_GPIO_PIN, GPIO_PIN_RESET);
  HAL_Delay(20U);
  HAL_GPIO_WritePin(DHT11_GPIO_PORT, DHT11_GPIO_PIN, GPIO_PIN_SET);
  Delay_Us(30U);
  DHT11_Set_Input();

  if (!Wait_Pin_State(DHT11_GPIO_PORT, DHT11_GPIO_PIN, GPIO_PIN_RESET, 100U))
  {
    return 0U;
  }
  if (!Wait_Pin_State(DHT11_GPIO_PORT, DHT11_GPIO_PIN, GPIO_PIN_SET, 100U))
  {
    return 0U;
  }
  if (!Wait_Pin_State(DHT11_GPIO_PORT, DHT11_GPIO_PIN, GPIO_PIN_RESET, 100U))
  {
    return 0U;
  }

  for (byte_index = 0U; byte_index < 5U; byte_index++)
  {
    for (bit_index = 0U; bit_index < 8U; bit_index++)
    {
      raw[byte_index] <<= 1;
      if (!Wait_Pin_State(DHT11_GPIO_PORT, DHT11_GPIO_PIN, GPIO_PIN_SET, 80U))
      {
        return 0U;
      }
      high_start = DWT->CYCCNT;
      if (!Wait_Pin_State(DHT11_GPIO_PORT, DHT11_GPIO_PIN, GPIO_PIN_RESET, 120U))
      {
        return 0U;
      }
      high_us = (DWT->CYCCNT - high_start) / g_cycles_per_us;
      if (high_us > 40U)
      {
        raw[byte_index] |= 1U;
      }
    }
  }

  if (((uint8_t)(raw[0] + raw[1] + raw[2] + raw[3])) != raw[4])
  {
    return 0U;
  }

  data->humidity = raw[0];
  data->temperature = raw[2];
  return 1U;
}

static void DWT_Delay_Init(void)
{
  g_cycles_per_us = SystemCoreClock / 1000000U;
  if (g_cycles_per_us == 0U)
  {
    g_cycles_per_us = 1U;
  }
  CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
  DWT->CYCCNT = 0U;
  DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;
}

static void Delay_Us(uint32_t us)
{
  uint32_t start = DWT->CYCCNT;
  uint32_t ticks = us * g_cycles_per_us;

  while ((DWT->CYCCNT - start) < ticks)
  {
  }
}

static uint8_t Wait_Pin_State(GPIO_TypeDef *port, uint16_t pin, GPIO_PinState state, uint32_t timeout_us)
{
  uint32_t start = DWT->CYCCNT;
  uint32_t timeout_ticks = timeout_us * g_cycles_per_us;

  while (HAL_GPIO_ReadPin(port, pin) != state)
  {
    if ((DWT->CYCCNT - start) > timeout_ticks)
    {
      return 0U;
    }
  }
  return 1U;
}

static void DHT11_Set_Output(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  GPIO_InitStruct.Pin = DHT11_GPIO_PIN;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_OD;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(DHT11_GPIO_PORT, &GPIO_InitStruct);
}

static void DHT11_Set_Input(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  GPIO_InitStruct.Pin = DHT11_GPIO_PIN;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(DHT11_GPIO_PORT, &GPIO_InitStruct);
}
