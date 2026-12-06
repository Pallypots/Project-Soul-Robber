/* Area m1, file 660: random hop launch and landing (0x00109EA0). Names inferred. */
#include <stdint.h>

typedef struct M1HpO660 {
    uint8_t unk00[0x50];
    float   y50;            /* +0x50 */
    uint8_t unk54[0x128 - 0x54];
    uint8_t b128;           /* +0x128 */
} M1HpO660;
typedef struct M1HpC660 {
    uint8_t unk00[0x68];
    float   t68;            /* +0x68 */
    uint8_t unk6C[0xA8 - 0x6C];
    int32_t stateA8;        /* +0xA8 */
    uint8_t unkAC[8];
    float   accB4;          /* +0xB4 */
    float   velB8;          /* +0xB8 */
    float   velBC;          /* +0xBC */
    float   velC0;          /* +0xC0 */
    uint8_t unkC4[8];
    float   spinCC;         /* +0xCC */
} M1HpC660;
extern float m1_fps42C964;
extern float m1_frameRate42C85C;
int  aab_Rand(void);
void r2e_Part5Event(M1HpO660 *o, int k);    /* regargs: o=ESI k=EDI */
void sub_000F3F00(M1HpO660 *o, float t);

/* 0x00109EA0: state 0 waits 1.23 s, swinging o by 0x0F3F00, then launches
   a random hop over 0.9 s (sideways -7..-3, up -10..-5 under gravity -8)
   with a spin that reverses on the way back down; state 1 ends the hop on
   landing (flags 0x18) with part 5 event 2. */
void m1_Hop109EA0(M1HpO660 *o, M1HpC660 *c)
{
    float k, a, b, inv, t;
    volatile float two = 2.0f;  /* keeps the * 2.0 a multiply */

    switch (c->stateA8) {
    case 0:
        if (!(c->t68 < 1.23)) {
            k = m1_fps42C964 * 0.899999976f;
            a = ((float)aab_Rand() * 6.10370189e-05f - 1.0f) * two - 5.0f;
            b = ((float)aab_Rand() * 6.10370189e-05f - 1.0f) * 2.5f - 7.5f;
            inv = 1.0f / k;
            c->accB4 = b * -8.0f / (k * k);
            c->velB8 = m1_frameRate42C85C * 0.0f;
            c->velBC = inv * b * 4.0f;
            c->velC0 = inv * a;
            c->spinCC = (o->y50 + 9.42477798f) * inv;
            sub_000F3F00(o, 0.5f);
            c->t68 = 0.0f;
            c->stateA8 = 1;
            return;
        }
        t = (float)((1.23 - c->t68) * 0.6385351099619051 + 2.35619455575943);
        if ((o->y50 > 0.0f && t > o->y50) || (o->y50 > 0.0f - t && 0.0f >= o->y50))
            c->spinCC *= -1.0f;
        sub_000F3F00(o, (float)(c->t68 * 0.5f * 0.8130081300813008));
        return;
    case 1:
        if (c->velBC > 0.0f && (o->b128 & 0x18)) {
            o->y50 = 0.0f;
            c->t68 = 0.0f;
            r2e_Part5Event(o, 2);
        }
        return;
    }
}
