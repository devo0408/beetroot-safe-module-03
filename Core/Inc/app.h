#ifndef APP_H
#define APP_H

#include "main.h"

#define APP_PIN_LENGTH 4

typedef struct
{
  TIM_HandleTypeDef *encoder_htim;
  uint8_t pin_code[APP_PIN_LENGTH];
} App_Parameters;

void App_Init(const App_Parameters *params);
void App_Loop(void);

#endif /* APP_H */
