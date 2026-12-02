#ifndef SEVEN_SEGMENT_H
#define SEVEN_SEGMENT_H

#include <stdint.h>

void SevenSeg_Clear(void);
void SevenSeg_ShowSegments(uint8_t segments);
void SevenSeg_ShowDigit(uint8_t digit);

#endif /* SEVEN_SEGMENT_H */
