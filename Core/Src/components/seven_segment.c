#include "seven_segment.h"
#include "main.h"

/* BLS-1106BB: загальний анод, сегменти A..G, DP на PB3..PB10 підряд.
   Біт 0 = A ... біт 6 = G, біт 7 = DP; 1 означає "сегмент світиться". */
#define SEG_SHIFT 3
#define SEG_MASK  0xFFu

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

/* Загальний анод: сегмент світиться при 0 на піні, тому увімкнені сегменти скидаємо, решту ставимо в 1.
   Один запис у BSRR оновлює всі 8 пінів одночасно. */
void SevenSeg_ShowSegments(uint8_t segments)
{
  uint32_t off = (uint32_t)(~segments & SEG_MASK) << SEG_SHIFT;
  uint32_t on  = (uint32_t)(segments & SEG_MASK) << SEG_SHIFT;
  GPIOB->BSRR = off | (on << 16);
}

void SevenSeg_ShowDigit(uint8_t digit)
{
  if (digit < SEG_DIGITS)
  {
    SevenSeg_ShowSegments(seg_digits[digit]);
  }
}
