/* Area b10, file 6: rocking spin of a pawn (0x00109C00). Names inferred. */
#include <stdint.h>
#include <xmmintrin.h>
#include "b10.h"

typedef struct B10Spin6 {
    uint8_t unk000[0x54];
    float   dir54;               /* +0x54 sign picks the exit mode */
    uint8_t unk058[0x68 - 0x58];
    float   t68;                 /* +0x68 time in the spin */
    uint8_t unk06C[0xA8 - 0x6C];
    int32_t stA8;                /* +0xA8 0 = idle, 1 = spinning */
    uint8_t unk0AC[0xB4 - 0xAC];
    float   fB4, fB8, fBC, fC0;  /* +0xB4 */
    float   fC4;                 /* +0xC4 */
    uint8_t unk0C8[4];
    float   rateCC;              /* +0xCC angle step per frame */
    uint8_t unk0D0[0xF8 - 0xD0];
    float   lenF8;               /* +0xF8 spin length */
} B10Spin6;

extern float aec_fps42C964;
int  sub_001C7EE1(void);                                 /* rand */
void r2_SetComp5Mode(B10Pawn *o, int mode);              /* regargs: o=ESI mode=EDI */
void r2e_Part5Event(B10Pawn *o, int mode);               /* same function (0x108B80); the alias keeps the two calls apart */

/* 0x00109C00: state 0 starts a spin of random length 1.4..2.9 s when +0xBC is
   positive and pawn flags 0x18 are set (pawn angle to pi, a quarter turn per
   length/4 s). State 1 rocks the pawn angle toward +-pi while t < 1.4, then
   eases it in; once t reaches the length, mode 0x19 or 0x1A by +0x54's sign. */
void b10_Spin109C00(B10Pawn *o, B10Spin6 *s)
{
    float d, p;

    switch (s->stA8) {
    case 0:
        if (s->fBC > 0.0f && (o->b128 & 0x18)) {
            s->lenF8 = (float)sub_001C7EE1() * 3.0518509e-05f * 1.5f + 1.4f;
            o->f50 = 3.1415927f;
            s->fB8 = s->fB4 = s->fC0 = s->fBC = 0.0f;
            s->rateCC = 1.5707964f / (s->lenF8 * 0.25f * aec_fps42C964);
            s->fC4 = s->t68 = 0.0f;
            s->stA8 = 1;
        }
        return;
    case 1:
        if (s->t68 >= s->lenF8) {
            if (s->dir54 > 0.0f)
                r2_SetComp5Mode(o, 0x19);
            else
                r2e_Part5Event(o, 0x1A);
            return;
        }
        d = (1.23f - s->t68) * 0.63853508f;
        if (1.4f > s->t68) {
            p = o->f50;
            if (p > 0.0f && 3.1415927f - d > p)
                d = _mm_cvtss_f32(_mm_mul_ss(_mm_set_ss(d), _mm_set_ss(2.0f)));
            else if (o->f50 > d - 3.1415927f && 0.0f >= o->f50)
                d *= -2.0f;
            else
                return;
            s->rateCC = d / (s->lenF8 * 0.25f * aec_fps42C964);
            return;
        }
        s->fC4 = 0.0f;
        if (o->f50 >= 0.0f)
            s->rateCC = (s->lenF8 - s->t68) * (3.1415927f - o->f50);
        else
            s->rateCC = (s->lenF8 - s->t68) * (-3.1415927f - o->f50);
        return;
    }
}
