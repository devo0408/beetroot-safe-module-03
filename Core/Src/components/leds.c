#include "leds.h"
#include "main.h"

#define LEDS_BLINK_MS 250

typedef struct
{
  GPIO_TypeDef *port;
  uint16_t pin;
} Led_Pin;

typedef struct
{
  const Led_Pin *pins;
  uint8_t size;
  uint8_t count; // how many LEDs are on in steady mode
  uint8_t blink; // 1 - all LEDs of the group blink, count is ignored
} Led_Group;

static const Led_Pin green_pins[] = {
  {LED_G1_GPIO_Port, LED_G1_Pin},
  {LED_G2_GPIO_Port, LED_G2_Pin},
  {LED_G3_GPIO_Port, LED_G3_Pin},
  {LED_G4_GPIO_Port, LED_G4_Pin},
};

static const Led_Pin red_pins[] = {
  {LED_R1_GPIO_Port, LED_R1_Pin},
  {LED_R2_GPIO_Port, LED_R2_Pin},
  {LED_R3_GPIO_Port, LED_R3_Pin},
};

static Led_Group green = {green_pins, sizeof(green_pins) / sizeof(green_pins[0]), 0, 0};
static Led_Group red   = {red_pins, sizeof(red_pins) / sizeof(red_pins[0]), 0, 0};

static uint8_t blink_on;
static uint32_t last_toggle;

static void Leds_Apply(const Led_Group *group)
{
  for (uint8_t i = 0; i < group->size; i++)
  {
    uint8_t on = group->blink ? blink_on : (i < group->count);
    HAL_GPIO_WritePin(group->pins[i].port, group->pins[i].pin, on ? GPIO_PIN_SET : GPIO_PIN_RESET);
  }
}

static void Leds_SetCount(Led_Group *group, uint8_t count)
{
  group->count = count;
  group->blink = 0;
  Leds_Apply(group);
}

static void Leds_StartBlink(Led_Group *group)
{
  group->blink = 1;
  blink_on = 1;
  last_toggle = HAL_GetTick();
  Leds_Apply(group);
}

void Leds_Init(void)
{
  Leds_SetCount(&green, 0);
  Leds_SetCount(&red, 0);
}

void Leds_SetGreenCount(uint8_t count)
{
  Leds_SetCount(&green, count);
}

void Leds_SetRedCount(uint8_t count)
{
  Leds_SetCount(&red, count);
}

void Leds_BlinkGreen(void)
{
  Leds_StartBlink(&green);
}

void Leds_BlinkRed(void)
{
  Leds_StartBlink(&red);
}

void Leds_Update(void)
{
  if (!green.blink && !red.blink)
  {
    return;
  }

  if (HAL_GetTick() - last_toggle >= LEDS_BLINK_MS)
  {
    last_toggle = HAL_GetTick();
    blink_on = !blink_on;

    if (green.blink)
    {
      Leds_Apply(&green);
    }

    if (red.blink)
    {
      Leds_Apply(&red);
    }
  }
}
