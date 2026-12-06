/* Area m1, file 666: knock-back recovery sequence (0x001296D0). Names inferred. */
#include <stdint.h>

typedef struct M1KbT666 {
    uint8_t  unk00[4];
    uint32_t flags04;       /* +0x04 */
    uint8_t  unk08[0x18];
    float    v20[4];        /* +0x20 */
    uint8_t  unk30[0x20];
    float    sc50[3];       /* +0x50 */
    uint8_t  unk5C[0x90 - 0x5C];
    float    speed90;       /* +0x90 */
} M1KbT666;
typedef struct M1KbB666 {
    uint8_t   unk00[0x20];
    uint8_t   b20;          /* +0x20 */
    uint8_t   unk21[0x58 - 0x21];
    int32_t   step58;       /* +0x58 */
    uint8_t   unk5C[8];
    int32_t   act64;        /* +0x64 */
    uint8_t   unk68[0x278 - 0x68];
    M1KbT666 *t278;         /* +0x278 */
} M1KbB666;
typedef struct M1KbO666 {
    uint8_t unk00[0x30];
    void   *anim30;         /* +0x30 */
    uint8_t unk34[0x60 - 0x34];
    float   pos60[4];       /* +0x60 */
    uint8_t unk70[0x128 - 0x70];
    uint8_t b128;           /* +0x128 */
} M1KbO666;
extern float m1_frameUnits42C858;
void  sub_000ED780(void *o);
int   sub_000833E0(void *anim);
void  sub_001456E0(M1KbO666 *o, M1KbB666 *b, int st, int k);
float r4_Distance(const float *a, const float *b);
void  r2_BodySetMotion(M1KbB666 *b, int a, int c, int d, float t);   /* regargs: b=EAX */
int   aab_Rand(void);
void  sub_0011F2B0(M1KbO666 *obj, int k, M1KbB666 *a);              /* regargs: obj=EDI k=EBX */
int   r2_PlayerOutOfReach(M1KbB666 *act, M1KbO666 *self);            /* regargs: act=EAX self=ESI */

/* 0x001296D0: o was knocked back: after the hit animation play the slide
   act (0x34/0x37 -> +1), move on once grounded or 40 away from the hit
   point, play the get-up act (+1 again), then pick a speed of 1..2.5 and
   the next state (0x2F when flagged, 0x11 out of reach, 7 when held, 1).
   While in the first steps the body squashes back to shape. A flagged body
   is simply destroyed. */
void m1_KnockBack1296D0(M1KbO666 *o, M1KbB666 *b)
{
    M1KbT666 *t = b->t278;
    float d;
    int st;

    if (t->flags04 & 0x400) {
        sub_000ED780(o);
        return;
    }
    switch (b->step58) {
    case 0:
        if (!sub_000833E0(o->anim30))
            break;
        b->step58++;
    case 1:
        if (b->act64 == 0x34)
            st = 0x35;
        else if (b->act64 == 0x37)
            st = 0x38;
        else
            for (;;);
        sub_001456E0(o, b, st, 0);
        b->step58++;
    case 2:
        d = r4_Distance(o->pos60, t->v20);
        if (!(o->b128 & 0x1E) && !(d >= 40.0f))
            break;
        goto motion;
    case 3:
        if (!sub_000833E0(o->anim30))
            break;
        b->step58++;
    case 4:
        if (b->act64 == 0x35)
            st = 0x36;
        else if (b->act64 == 0x38)
            st = 0x39;
        else
            for (;;);
        sub_001456E0(o, b, st, 0);
motion:
        r2_BodySetMotion(b, 0, 0, 0, m1_frameUnits42C858 * 0.0333333351f);
        b->step58++;
        break;
    case 5:
        if (!sub_000833E0(o->anim30))
            break;
        b->step58++;
    case 6:
        t->speed90 = (float)aab_Rand() * 3.05185094e-05f * 1.5f + 1.0f;
        if (t->flags04 & 0x20) {
            sub_0011F2B0(o, 0x2F, b);
            return;
        }
        if (r2_PlayerOutOfReach(b, o)) {
            sub_0011F2B0(o, 0x11, b);
            return;
        }
        if (b->b20 & 1) {
            sub_0011F2B0(o, 7, b);
            return;
        }
        sub_0011F2B0(o, 1, b);
        return;
    }
    if (b->step58 <= 2) {
        t->sc50[0] = (1.0f - m1_frameUnits42C858 * 0.0199999996f) * t->sc50[0];
        t->sc50[1] = (m1_frameUnits42C858 * 0.0199999996f + 1.0f) * t->sc50[1];
        t->sc50[2] = (1.0f - m1_frameUnits42C858 * 0.0199999996f) * t->sc50[2];
    }
}
