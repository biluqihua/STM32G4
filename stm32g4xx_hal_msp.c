#include "keys.h"
#include "board_config.h"

static uint8_t Keys_Read_Raw(void);

void Keys_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;

  GPIO_InitStruct.Pin = KEY_B1_GPIO_PIN;
  HAL_GPIO_Init(KEY_B1_GPIO_PORT, &GPIO_InitStruct);
  GPIO_InitStruct.Pin = KEY_B2_GPIO_PIN;
  HAL_GPIO_Init(KEY_B2_GPIO_PORT, &GPIO_InitStruct);
  GPIO_InitStruct.Pin = KEY_B3_GPIO_PIN;
  HAL_GPIO_Init(KEY_B3_GPIO_PORT, &GPIO_InitStruct);
  GPIO_InitStruct.Pin = KEY_B4_GPIO_PIN;
  HAL_GPIO_Init(KEY_B4_GPIO_PORT, &GPIO_InitStruct);
}

uint8_t Keys_Process(void)
{
  static uint8_t last_raw_state = 0U;
  static uint8_t stable_state = 0U;
  static uint32_t last_change_ms = 0U;
  uint8_t raw_state;
  uint8_t pressed_state;
  uint32_t now_ms;

  raw_state = Keys_Read_Raw();
  now_ms = HAL_GetTick();

  if (raw_state != last_raw_state)
  {
    last_raw_state = raw_state;
    last_change_ms = now_ms;
    return 0U;
  }

  if (((now_ms - last_change_ms) < KEY_DEBOUNCE_MS) || (raw_state == stable_state))
  {
    return 0U;
  }

  pressed_state = raw_state & (uint8_t)(~stable_state);
  stable_state = raw_state;
  return pressed_state;
}

static uint8_t Keys_Read_Raw(void)
{
  uint8_t key_state = 0U;

  if (HAL_GPIO_ReadPin(KEY_B1_GPIO_PORT, KEY_B1_GPIO_PIN) == KEY_ACTIVE_STATE)
  {
    key_state |= KEY_B1_EVENT;
  }
  if (HAL_GPIO_ReadPin(KEY_B2_GPIO_PORT, KEY_B2_GPIO_PIN) == KEY_ACTIVE_STATE)
  {
    key_state |= KEY_B2_EVENT;
  }
  if (HAL_GPIO_ReadPin(KEY_B3_GPIO_PORT, KEY_B3_GPIO_PIN) == KEY_ACTIVE_STATE)
  {
    key_state |= KEY_B3_EVENT;
  }
  if (HAL_GPIO_ReadPin(KEY_B4_GPIO_PORT, KEY_B4_GPIO_PIN) == KEY_ACTIVE_STATE)
  {
    key_state |= KEY_B4_EVENT;
  }

  return key_state;
}
