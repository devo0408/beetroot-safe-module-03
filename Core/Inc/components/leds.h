#ifndef LEDS_H
#define LEDS_H

#include <stdint.h>

void Leds_Init(void);

void Leds_SetGreenCount(uint8_t count);
void Leds_SetRedCount(uint8_t count);
void Leds_BlinkGreen(void);
void Leds_BlinkRed(void);

void Leds_Update(void);

#endif /* LEDS_H */
