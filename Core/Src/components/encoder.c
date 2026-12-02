#include "encoder.h"

/* KY-040 дає 4 відліки таймера на один клац. */
#define ENC_COUNTS_PER_CLICK 4
#define ENC_DEBOUNCE_MS      20

static TIM_HandleTypeDef *enc_htim;

/* Таймер рахує по колу 0..positions*4-1, тому перехід останньої позиції в 0 і назад відбувається апаратно. */
void Encoder_Init(TIM_HandleTypeDef *htim, uint8_t positions)
{
  enc_htim = htim;
  __HAL_TIM_SET_AUTORELOAD(enc_htim, positions * ENC_COUNTS_PER_CLICK - 1);
  HAL_TIM_Encoder_Start(enc_htim, TIM_CHANNEL_ALL);
  Encoder_Reset();
}

uint8_t Encoder_GetPosition(void)
{
  return (uint8_t)(__HAL_TIM_GET_COUNTER(enc_htim) / ENC_COUNTS_PER_CLICK);
}

void Encoder_Reset(void)
{
  __HAL_TIM_SET_COUNTER(enc_htim, 0);
}

uint8_t Encoder_ButtonClicked(void)
{
  static uint8_t prev_state = GPIO_PIN_SET;
  static uint32_t last_change = 0;
  uint8_t state = HAL_GPIO_ReadPin(ENC_SW_GPIO_Port, ENC_SW_Pin);
  uint8_t clicked = 0;

  if (state != prev_state && (HAL_GetTick() - last_change) > ENC_DEBOUNCE_MS)
  {
    last_change = HAL_GetTick();
    if (state == GPIO_PIN_RESET)
    {
      clicked = 1;
    }
    prev_state = state;
  }
  return clicked;
}
