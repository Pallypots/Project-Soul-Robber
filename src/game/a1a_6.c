/* Area a1a, file 6: select an output channel (0x001A1D50). Names inferred. */
#include "a1a.h"

void OOG_STDCALL sub_001D1C10(int *out);         /* current channel */
void OOG_STDCALL sub_001D1C30(int v);            /* set channel */
extern int32_t a1a_g4046D8[9];                   /* 0x004046D8 channel values */
extern int32_t a1a_g4046D4;                      /* 0x004046D4 selected index */

/* 0x001A1D50: select channel i: 2 when i is not a valid index (the
   original's test is i >= 9 && i > 0), -1 when it is already current, else
   set it and remember i (0). A volatile i keeps both compares. */
int a1a_SelectChannel1A1D50(int i)
{
    volatile int iv;
    int cur;
    iv = i;
    if (iv >= 9 && iv > 0)
        return 2;
    sub_001D1C10(&cur);
    if (a1a_g4046D8[i] == cur)
        return -1;
    sub_001D1C30(a1a_g4046D8[i]);
    a1a_g4046D4 = i;
    return 0;
}
