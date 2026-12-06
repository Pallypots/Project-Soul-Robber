/* Area m1, file 650: orbiting body step (0x001067E0). Names inferred. */
#include <stdint.h>

typedef struct M1OrbIn650 { uint8_t unk00[0x70]; float in70; uint8_t unk74[4]; float in78; } M1OrbIn650;
typedef struct M1OrbO650 {
    uint8_t     unk00[0x34];
    M1OrbIn650 *in34;       /* +0x34 */
    uint8_t     unk38[0x54 - 0x38];
    float       yaw54;      /* +0x54 */
    uint8_t     unk58[8];
    float       pos60[4];   /* +0x60 */
} M1OrbO650;
typedef struct M1OrbS650 { uint8_t unk00[0xA0]; float angA0; float radA4; } M1OrbS650;
M1OrbS650 *sub_0001D960(M1OrbO650 *o, int k);
int   sub_000E3380(void);
float m1_Sinf1A3ED0(float x);
float m1_Cosf1A3EE0(float x);

/* 0x001067E0: advance o around its orbit by its input (angle by 1.32 times
   +0x78 within one 502.65 turn, radius in by 1.2 times +0x70), place it at
   radius 55 - r on x and 80 - r (+10) on z from the angle, face it a quarter
   turn on and raise it by one. In stage modes 2, 4 and 5 the angle resets and
   the radius only takes the input. regargs: o=ESI. */
void m1_OrbitStep1067E0(M1OrbO650 *o)
{
    M1OrbS650 *s = sub_0001D960(o, 5);
    float y;

    if (sub_000E3380() == 2 || sub_000E3380() == 4 || sub_000E3380() == 5) {
        s->angA0 = 0.0f;
        s->radA4 -= o->in34->in70;
        o->pos60[0] = 0.0f;
        o->pos60[1] += 1.0f;
        o->pos60[2] = 80.0f - s->radA4 + 10.0f;
        o->pos60[3] = 1.0f;
        return;
    }
    s->angA0 -= o->in34->in78 * 1.32000005f;
    s->radA4 -= o->in34->in70 * 1.20000005f;
    if (0.0f > s->angA0)
        s->angA0 += 502.654846f;
    if (s->angA0 > 502.654846f)
        s->angA0 -= 502.654846f;
    o->yaw54 = s->angA0 * 0.0125000002f;
    if (o->yaw54 > 3.14159274f)
        o->yaw54 -= 6.28318548f;
    o->pos60[0] = m1_Sinf1A3ED0(o->yaw54) * (55.0f - s->radA4);
    y = o->yaw54 + 4.71238899f;
    o->pos60[2] = m1_Cosf1A3EE0(o->yaw54) * (80.0f - s->radA4) + 10.0f;
    o->yaw54 = y;
    if (y > 3.14159274f)
        o->yaw54 = y - 6.28318548f;
    o->pos60[1] += 1.0f;
    o->pos60[3] = 1.0f;
}
