/* Area m1, file 665: fire a shot at a target (0x000C5F80). Names inferred. */
#include <stdint.h>

typedef struct M1ShS665 {
    uint8_t unk00[0x24];
    float   v24[4];         /* +0x24 */
    float   v34[4];         /* +0x34 */
    uint8_t unk44[0x318 - 0x44];
    void   *lock318;        /* +0x318 */
    int32_t cur31C;         /* +0x31C */
    uint8_t unk320[0x3A8 - 0x320];
    int32_t kind3A8[0x60];  /* +0x3A8 */
    int32_t slot528[8];     /* +0x528 */
} M1ShS665;
typedef struct M1ShO665 {
    uint8_t unk00[4];
    int32_t kind04;         /* +0x04 */
    uint8_t unk08[0x58];
    float   pos60[4];       /* +0x60 */
} M1ShO665;
typedef struct M1ShD665 { int32_t i00; int32_t hit04; uint8_t unk08[0xC8]; } M1ShD665;
void  sub_000CF2C0(M1ShS665 *s, float *out);
void  sub_000CF2C0b(M1ShS665 *s, float *out);   /* alias: keeps the two plain calls apart */
void  aab_Vec1AD9F0(float *d, const float *a, const float *b);
void  sub_000F5D40(void *d, const void *s);
float sub_00082D70(const float *v);
void  sub_001AD7E0(float *d, const float *s);
float aac_Dot3(const float *a, const float *b);
void  sub_001ADBA0(float *d, const float *s, float k);
void  sub_000C4B70(M1ShD665 *d);
int   sub_000C5D20(M1ShS665 *s, M1ShO665 *o, M1ShD665 *d, const float *p, const float *v);
int   sub_000C5E70(M1ShS665 *s, M1ShO665 *o, M1ShD665 *d, const float *p, const float *v);
void  sub_000C56B0(M1ShO665 *o);

/* 0x000C5F80: shoot from s at o. With mode 0 or no lock the aim is s's
   facing; otherwise the flat direction from the weapon point (+0x24 for
   weapon kind 12, else +0x34) to o is used, unless it points away from
   the facing, o is within 5, or it is more than 60 degrees off vertical
   alignment, in which case the facing is used. The aim is scaled by 3 and
   sent as a 42 hit through 0x0C5D20 (0x0C5E70 for kind 12 targets). */
void m1_ShootAt0C5F80(M1ShS665 *s, M1ShO665 *o, int mode)
{
    float v[4];
    float b[4];
    float a[4];
    float len;
    float c[4];
    M1ShD665 d;

    v[0] = 0.0f;
    v[1] = 0.0f;
    v[2] = 0.0f;
    v[3] = 1.0f;
    if (o == 0)
        return;
    if (mode == 0) {
        sub_000CF2C0(s, v);
        goto scale;
    }
    a[0] = 0.0f;
    a[1] = 0.0f;
    a[2] = 0.0f;
    a[3] = 1.0f;
    b[0] = 0.0f;
    b[1] = 0.0f;
    b[2] = 0.0f;
    b[3] = 1.0f;
    c[0] = 0.0f;
    c[1] = 0.0f;
    c[2] = 0.0f;
    c[3] = 1.0f;
    if (s->lock318 == 0) {
        sub_000CF2C0b(s, v);
        goto scale;
    }
    sub_000CF2C0(s, a);
    aab_Vec1AD9F0(v, s->kind3A8[s->slot528[s->cur31C]] == 12 ? s->v24 : s->v34, o->pos60);
    sub_000F5D40(b, v);
    b[1] = 0.0f;
    len = sub_00082D70(b);
    sub_001AD7E0(b, b);
    sub_001AD7E0(v, v);
    if (aac_Dot3(b, a) > 0.0f && len > 5.0f) {
        c[1] = (0.0f > b[1]) ? -1.0f : 1.0f;
        if (!(aac_Dot3(v, c) >= 0.5f))
            goto scale;
    }
    sub_000F5D40(v, a);
scale:
    sub_001ADBA0(v, v, 3.0f);
    sub_000C4B70(&d);
    d.hit04 = 0x2A;
    if (o->kind04 != 12)
        sub_000C5D20(s, o, &d, o->pos60, v);
    else
        sub_000C5E70(s, o, &d, o->pos60, v);
    sub_000C56B0(o);
}
