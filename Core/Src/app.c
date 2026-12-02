#include "app.h"
#include "encoder.h"
#include "seven_segment.h"

#define APP_DIGITS 10

static volatile uint8_t enc_digit = 0;
static volatile uint8_t enc_button_pressed = 0;

void App_Init(const App_Parameters *params)
{
  SevenSeg_Clear();
  Encoder_Init(params->encoder_htim, APP_DIGITS);
  SevenSeg_ShowDigit(enc_digit);
}

void App_Loop(void)
{
  uint8_t digit = Encoder_GetPosition();
  if (digit != enc_digit)
  {
    enc_digit = digit;
    SevenSeg_ShowDigit(enc_digit);
  }

  if (Encoder_ButtonClicked())
  {
    enc_button_pressed = 1;
    Encoder_Reset();
  }
}
