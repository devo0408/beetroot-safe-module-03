#include "relay.h"
#include "main.h"

#define RELAY_ACTIVE_LEVEL   GPIO_PIN_SET
#define RELAY_INACTIVE_LEVEL GPIO_PIN_RESET

void Relay_Init(void)
{
  Relay_Close();
}

void Relay_Open(void)
{
  HAL_GPIO_WritePin(RELAY_GPIO_Port, RELAY_Pin, RELAY_ACTIVE_LEVEL);
}

void Relay_Close(void)
{
  HAL_GPIO_WritePin(RELAY_GPIO_Port, RELAY_Pin, RELAY_INACTIVE_LEVEL);
}
