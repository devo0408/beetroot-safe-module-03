#ifndef ENCODER_H
#define ENCODER_H

#include "main.h"

void Encoder_Init(TIM_HandleTypeDef *htim, uint8_t positions);
void Encoder_Reset(void);

uint8_t Encoder_GetPosition(void);
uint8_t Encoder_ButtonClicked(void);

#endif /* ENCODER_H */
