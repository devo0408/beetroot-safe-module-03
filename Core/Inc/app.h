#ifndef APP_H
#define APP_H

#include "main.h"

typedef struct
{
  TIM_HandleTypeDef *encoder_htim;
} App_Parameters;

void App_Init(const App_Parameters *params);
void App_Loop(void);

#endif /* APP_H */
