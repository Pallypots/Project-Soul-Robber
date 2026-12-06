/* Area m1, file 614: clear the four AI slots and their timers (0x00188FD0). Names inferred. */
#include <stdint.h>

typedef struct M1AiSlot614 {   /* 0x4C bytes */
    int32_t i00, i04;
    uint8_t unk08[0x44 - 8];
    int32_t i44, i48;
} M1AiSlot614;

typedef struct M1AiTime614 {   /* 0x10 bytes */
    int32_t i0;
    float   f4;
    int32_t i8, iC;
} M1AiTime614;

extern M1AiSlot614 m1_aiSlots3FE988[4];          /* 0x003FE988 */
extern M1AiTime614 m1_aiTimes3FEAD0[4];          /* 0x003FEAD0 */

/* 0x00188FD0: clear the four slots and timers. The original inlines a
   null-checked clear for each element and walks the arrays with pointers
   biased to +0x44 and +0x08; volatile walk pointers keep those biases
   and the null tests. */
void m1_AiSlotsClear188FD0(void)
{
    int32_t *volatile a;        /* volatile walk pointers keep the original's biases */
    int32_t *volatile t;
    int32_t *p;
    for (a = &m1_aiSlots3FE988[0].i44, t = &m1_aiTimes3FEAD0[0].i8;
         (intptr_t)a < (intptr_t)&m1_aiSlots3FE988[4].i44; a += 0x4C / 4, t += 0x10 / 4) {
        p = a;
        if ((uint8_t *)p - 0x44 != 0) {
            p[-17] = 0;                 /* i00 */
            p[-16] = 0;                 /* i04 */
            p[0] = 0;                   /* i44 */
            p[1] = 0;                   /* i48 */
        }
        p = t;
        if ((uint8_t *)p - 8 != 0) {
            p[-2] = 0;                  /* i0 */
            ((float *)p)[-1] = 0.0f;    /* f4 */
            p[0] = 0;                   /* i8 */
            p[1] = 0;                   /* iC */
        }
    }
}
