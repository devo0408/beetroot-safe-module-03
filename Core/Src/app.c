#include <string.h>

#include "app.h"
#include "encoder.h"
#include "leds.h"
#include "relay.h"
#include "seven_segment.h"

#define APP_DIGITS       10
#define APP_MAX_ATTEMPTS 3

typedef enum
{
  APP_STATE_ENTER, // entering the pin code
  APP_STATE_UNLOCKED,
  APP_STATE_LOCKED,
} App_State;

static App_State state;

static uint8_t pin_code[APP_PIN_LENGTH]; // copy, app_params lives on the main() stack
static uint8_t entered[APP_PIN_LENGTH];

static uint8_t entered_count; //  green LEDs
static uint8_t attempts_left; // red LEDs
static uint8_t shown_digit;

static void App_CheckPin(void)
{
  entered_count = 0;

  if (memcmp(entered, pin_code, APP_PIN_LENGTH) == 0)
  {
    state = APP_STATE_UNLOCKED;
    Relay_Open();
    Leds_SetRedCount(0);
    Leds_BlinkGreen();
    SevenSeg_Clear();
    return;
  }

  attempts_left--;
  Leds_SetGreenCount(0);

  if (attempts_left == 0)
  {
    state = APP_STATE_LOCKED;
    Leds_BlinkRed();
    SevenSeg_Clear();
  }
  else
  {
    Leds_SetRedCount(attempts_left);
  }
}

void App_Init(const App_Parameters *params)
{
  memcpy(pin_code, params->pin_code, APP_PIN_LENGTH);
  state = APP_STATE_ENTER;
  entered_count = 0;
  attempts_left = APP_MAX_ATTEMPTS;

  Relay_Init();
  Leds_Init();
  Leds_SetRedCount(attempts_left);

  SevenSeg_Clear();
  Encoder_Init(params->encoder_htim, APP_DIGITS);
  shown_digit = Encoder_GetPosition();
  SevenSeg_ShowDigit(shown_digit);
}

void App_Loop(void)
{
  Leds_Update();

  if (state != APP_STATE_ENTER)
  {
    return; // The APP is licked, once the Relay is closed or limit of attempts are reached
  }

  uint8_t digit = Encoder_GetPosition();
  if (digit != shown_digit)
  {
    shown_digit = digit;
    SevenSeg_ShowDigit(shown_digit);
  }

  if (Encoder_ButtonClicked())
  {
    entered[entered_count++] = digit;
    Leds_SetGreenCount(entered_count);
    Encoder_Reset(); // next digit starts from 0

    if (entered_count == APP_PIN_LENGTH)
    {
      App_CheckPin();
    }
  }
}
