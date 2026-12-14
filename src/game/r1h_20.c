/* Area r1h, group 20: screen-filter texture pass 0x000396E0. Names inferred. */
#include "r1h.h"

/* sub_00012300 takes its two 64-bit operands as (low, high) 32-bit pairs. */
extern int32_t r1e_g42CAF0;   /* 0x0042CAF0 interlace flag */

#define R1H_LO(q) ((int)(uint32_t)(q))
#define R1H_HI(q) ((int)(uint32_t)((q) >> 32))

/* 0x000396E0: append the default texture's base pointer, the z buffer (the
   second half when interlaced), the frame register and a fixed state to the
   GS packet p. Returns the new packet end. */
uint32_t *r1h_FiltTexPass396E0(uint32_t *p)
{
    R1hFrame *fr = sub_001BB230();
    R1hTex *t = (R1hTex *)sub_001B9650(-1);
    uint32_t v;
    uint64_t q;

    q = (uint64_t)(((uint32_t)t->q28 & 0x3FE0) | 0x1000000) >> 5;
    p = sub_00012300(p, 0x4C, 0, R1H_LO(q), R1H_HI(q));
    if (r1e_g42CAF0)
        q = ((uint64_t)r1h_zbuf3DCDA0 << 32) | 0x7000;
    else
        q = ((uint64_t)(r1h_zbuf3DCDA0 + 8) << 32) | 0x7000;
    p = sub_00012300(p, 0x18, 0, R1H_LO(q), R1H_HI(q));
    v = sub_001BB240(fr->c, fr->a, fr->b);
    q = v | ((uint64_t)fr->c << 24);
    p = sub_00012300(p, 0x4E, 0, R1H_LO(q), R1H_HI(q));
    return sub_00012300(p, 0x47, 0, 0x50000, 0);
}
