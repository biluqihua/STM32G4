#include "buzzer.h"
#include "board_config.h"

void Buzzer_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  GPIO_PinState inactive_level;

  __HAL_RCC_GPIOA_CLK_ENABLE();

  inactive_level = (BUZZER_ACTIVE_LEVEL == GPIO_PIN_SET) ? GPIO_PIN_RESET : GPIO_PIN_SET;
  HAL_GPIO_WritePin(BUZZER_GPIO_PORT, BUZZER_GPIO_PIN, inactive_level);

  GPIO_InitStruct.Pin = BUZZER_GPIO_PIN;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(BUZZER_GPIO_PORT, &GPIO_InitStruct);
}

void Buzzer_Set(uint8_t on)
{
  GPIO_PinState inactive_level;
  GPIO_PinState active_level;

  active_level = BUZZER_ACTIVE_LEVEL;
  inactive_level = (BUZZER_ACTIVE_LEVEL == GPIO_PIN_SET) ? GPIO_PIN_RESET : GPIO_PIN_SET;
  HAL_GPIO_WritePin(BUZZER_GPIO_PORT, BUZZER_GPIO_PIN, on ? active_level : inactive_level);
}
