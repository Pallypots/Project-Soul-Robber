/* Area r3c, file 6: glow fade sequence. Names inferred. */
#include "r3c.h"

typedef struct R3cGlow6 { uint8_t unk00[0x60]; float pos60[4]; float scale70[3]; uint8_t unk7C[0xD4]; uint8_t node150[4]; } R3cGlow6;
typedef struct R3cLink6 { uint8_t unk00[0x60]; float pos60[4]; } R3cLink6;
typedef struct R3cFol6 { int32_t kind00; uint8_t unk04[8]; R3cLink6 **objs0C; } R3cFol6;
typedef struct R3cSpin6 { uint8_t unk00[0xA0]; float angA0; } R3cSpin6;

void      sub_001892E0(void *f);
R3cSpin6 *a1b_FindLink(void *o, int kind);   /* 0x0001D960 */
void      sub_0001D610(void *n);
void      sub_000F5D40(float *d, const float *s);
void      sub_00188F90(R3cGlow6 *o);

/* 0x1896A0: drive the glow on o (scale = the level at 0x3FEAC8, at least 0.05) through
   its steps (0x3FEAB8): 0 after 0.5 s fade in over 0.7 s (4), then show both nodes
   held (1); after 2 s advance the spin by 80 pi (wrapping at 160 pi) (2); after 2.6 s
   show the nodes and fade out over 0.7 s (3); then finish (5, reset via 0x188F90).
   Followers of kind 2 at 0x3FEB10/0x3FEB14 are moved to o. Stack arg o. */
void r3c_GlowStep1896A0(R3cGlow6 *o)
{
    R3cSpin6 *s;
    float q;
    if (o == 0) return;
    sub_001892E0(r3c_i3FEB10);
    sub_001892E0(r3c_i3FEB14);
    if (r3c_s3FEAB8 == 5) return;
    switch (r3c_s3FEAB8) {
    case 0:
        if (r3c_f3FEABC >= 0.5f) {
            r3c_f3FEAC0 = 0.0f;
            r3c_f3FEAC4 = 0.7f;
            r3c_s3FEAB8 = 4;
        }
        break;
    case 4:
        q = sub_001065B0();
        r3c_f3FEAC8 = q * (1.0f - r3c_f3FEAC0 / r3c_f3FEAC4);
        r3c_f3FEAC0 = r3c_f3FEAC0 + r3c_frameSeconds;
        if (r3c_f3FEAC0 >= 0.7f) {
            r3c_s3FEAB8 = 1;
            r3c_f3FEAC8 = 0.05f;
            sub_0001D700(o);
            sub_0001D700(o->node150);
        }
        break;
    case 1:
        if (r3c_f3FEABC >= 2.0f) {
            s = a1b_FindLink(o, 5);
            s->angA0 = s->angA0 + 251.32742f;
            if (s->angA0 > 502.65485f) s->angA0 = s->angA0 - 502.65485f;
            r3c_s3FEAB8 = 2;
        }
        break;
    case 2:
        if (r3c_f3FEABC >= 2.6f) {
            r3c_f3FEAC0 = 0.0f;
            r3c_f3FEAC4 = 0.7f;
            r3c_s3FEAB8 = 3;
            sub_0001D610(o);
            sub_0001D610(o->node150);
        }
        break;
    case 3:
        q = sub_001065B0();
        r3c_f3FEAC8 = q * (r3c_f3FEAC0 / r3c_f3FEAC4);
        r3c_f3FEAC0 = r3c_f3FEAC0 + r3c_frameSeconds;
        if (r3c_f3FEAC0 >= 0.7f) {
            r3c_s3FEAB8 = 5;
            r3c_f3FEAC8 = sub_001065B0();
        }
        break;
    }
    if (0.05f > r3c_f3FEAC8) r3c_f3FEAC8 = 0.05f;
    o->scale70[2] = r3c_f3FEAC8;
    o->scale70[1] = r3c_f3FEAC8;
    o->scale70[0] = r3c_f3FEAC8;
    r3c_f3FEABC = r3c_f3FEABC + r3c_frameSeconds;
    if (r3c_i3FEB10 && ((R3cFol6 *)r3c_i3FEB10)->kind00 == 2)
        sub_000F5D40((*((R3cFol6 *)r3c_i3FEB10)->objs0C)->pos60, o->pos60);
    if (r3c_i3FEB14 && ((R3cFol6 *)r3c_i3FEB14)->kind00 == 2)
        sub_000F5D40((*((R3cFol6 *)r3c_i3FEB14)->objs0C)->pos60, o->pos60);
    if (r3c_s3FEAB8 == 5) sub_00188F90(o);
}
