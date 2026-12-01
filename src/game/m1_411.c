/* Area m1, file 411: rebuild the part slots. Names inferred. */
#include "m1_stepper.h"

extern void   *m1_fxModel3F92F0;
extern int32_t m1_fxCount3F92F4;
extern void   *m1_fxModel3F92F8;
extern int32_t m1_fxCount3F92FC;
/* 0x16FB60 takes the list in ESI; written as an ordinary parameter. */
void r3_FreeList16FB60(void *list);
void a3b_ObjForward(M1PartSlot *p);     /* 0x000341A0 */
void r1i_UnitsRelease(M1PartSlot *p);   /* 0x0001E550 */

/* 0x16FBC0: when the part table exists, free both effect lists, then reset the 12 slots:
   slots 5 and 11 become mode 9 id 0, slots 0-4 and 6-10 mode 8 numbered 0-4 in each half;
   each slot is forwarded and its units released. */
void m1_PartsReset16FBC0(void)
{
    int i, off;
    int volatile vo;   /* volatile: keeps both signed range tests (cl folds them into one unsigned test) */
    if (!m1_parts3F92EC)
        return;
    r3_FreeList16FB60(m1_fxModel3F92F0);
    m1_fxModel3F92F0 = 0;
    m1_fxCount3F92F4 = 0;
    r3_FreeList16FB60(m1_fxModel3F92F8);
    m1_fxModel3F92F8 = 0;
    m1_fxCount3F92FC = 0;
    /* The original runs the tests on the byte offset of each slot (i * 0x150). */
    for (i = 0, off = 0; off < 12 * (int)sizeof(M1PartSlot); i++, off += sizeof(M1PartSlot)) {
        M1PartSlot *p = (M1PartSlot *)((uint8_t *)m1_parts3F92EC + off);
        if (off == 5 * (int)sizeof(M1PartSlot) || off == 11 * (int)sizeof(M1PartSlot)) {
            p->mode = 9;
            p->id = 0;
        } else {
            p->mode = 8;
            vo = off;
            if (vo >= 0 && vo <= 4 * (int)sizeof(M1PartSlot))
                p->id = i;
            else if (vo >= 6 * (int)sizeof(M1PartSlot) && vo <= 10 * (int)sizeof(M1PartSlot))
                p->id = i - 6;
            else
                for (;;);
        }
        a3b_ObjForward(p);
        r1i_UnitsRelease(p);
    }
}
