#include "seven_segment.h"
#include "main.h"

#define SEG_SHIFT 3 // My segment pins on PB3 - PB10
#define SEG_MASK  0xFFu // 1111 1111

static const uint8_t seg_digits[] = {
  0x3F, /* 0 */
  0x06, /* 1 */
  0x5B, /* 2 */
  0x4F, /* 3 */
  0x66, /* 4 */
  0x6D, /* 5 */
  0x7D, /* 6 */
  0x07, /* 7 */
  0x7F, /* 8 */
  0x6F, /* 9 */
};

#define SEG_DIGITS (sizeof(seg_digits) / sizeof(seg_digits[0]))

void SevenSeg_Clear(void)
{
  SevenSeg_ShowSegments(0);
}

/*
 * BSRR changes bit state only when 1 in a bit cell
 */
void SevenSeg_ShowSegments(uint8_t segments)
{
  uint32_t off = (uint32_t)(~segments & SEG_MASK) << SEG_SHIFT; // disable all bits except what we need
  uint32_t on  = (uint32_t)(segments & SEG_MASK) << SEG_SHIFT; // enable all what we need
  GPIOB->BSRR = off | (on << 16); // bit by bit "or" set all 8 bits at the same time
}

void SevenSeg_ShowDigit(uint8_t digit)
{
  if (digit < SEG_DIGITS)
  {
    SevenSeg_ShowSegments(seg_digits[digit]);
  }
}
