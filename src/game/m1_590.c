/* Area m1, file 590: a homing hazard that flies at its owner's target (0x0009A580).
   Names inferred. */
#include <stdint.h>

typedef struct M1Host590 {
    uint8_t  unk00[4];
    int32_t  i04, i08;           /* +0x04 */
    uint8_t  unk0C[0x54];
    float    pos60[4];           /* +0x60 */
    uint8_t  unk70[0xF4 - 0x70];
    uint32_t uF4;                /* +0xF4 */
    uint8_t  unkF8[0x120 - 0xF8];
    uint32_t u120;               /* +0x120 */
    uint8_t  unk124[4];
    uint8_t  b128;               /* +0x128 bits 1-4: owner busy */
} M1Host590;
typedef struct M1Haz590 {
    uint32_t flags00;            /* +0x000 */
    uint8_t  unk04[0xC];
    float    f10;                /* +0x010 fade-in 0..1.5 */
    uint8_t  unk14[0x2C];
    int32_t  state40;            /* +0x040 */
    uint8_t  unk44[0x2C];
    float    v70[4];             /* +0x070 position */
    uint8_t  unk80[4];
    float    f84;                /* +0x084 heading */
    uint8_t  unk88[8];
    float    v90[4];             /* +0x090 velocity */
    float    vA0[4];             /* +0x0A0 */
    uint8_t  unkB0[0x40];
    float    vF0[4];             /* +0x0F0 aim point */
    float    f100;               /* +0x100 time left */
    float    f104;               /* +0x104 */
    uint8_t  unk108[0x14];
    uint32_t f11C;               /* +0x11C */
    M1Host590 *h120;             /* +0x120 */
} M1Haz590;
typedef struct M1Pl590 { uint8_t unk00[0x60]; float pos60[4]; } M1Pl590;

extern float m1_frameTime42C858, m1_frameRate42C85C;
extern M1Pl590 *g_playerObj;
void  sub_000A4870(M1Haz590 *o, float a);
void  sub_001AD940(float *m);
void  sub_001AD8E0(float *d, const float *s, float a);
void  sub_00145AA0(float *d, const float *a, const float *b, float t);
void  sub_001ADBA0(float *d, const float *s, float k);
void  sub_001AD7E0(float *d, const float *s);
void  sub_000F5D40(float *d, const float *s);
float sub_001B2770(const float *a, const float *b);
int   sub_00098090(M1Haz590 *o);
int   m1_EntTouchKinds098130(M1Haz590 *o);                   /* regargs: o=EAX */
int   m1_EntTouchAny098230(void);
int   sub_00097B20(M1Haz590 *o, int k);                      /* regargs: o=EBX */
int   sub_00145730(float t, int n);
int   sub_00171F10(int a, int b);
int   sub_000C46A0(void);
void  sub_000C4D30(M1Host590 *h, int k, float a, int fx, float b, float c, float d, float *pos, float *dir, float *up);
int   aab_Attach36750(M1Host590 *h, int k);
void  r6e_ActorShow(M1Haz590 *o, int on);
int   sub_000494D0(int id, const float *pos, int k);
void  sub_000A5440(M1Haz590 *o);

/* 0x0009A580: flags 0x400/0x800 force the end (0x32) or the turn-around (10); while
   active the hazard fades in. 0: launch along its heading tilted 10 degrees at 100/s;
   1: fly for 3 s while near the owner (ends on a hit or when the owner is busy);
   10/11: turn around and fly at the player; 0x32: stop and play the burst sound;
   0x33: spark effects for a second; 0x63: remove. */
void m1_Hazard9A580(M1Haz590 *o)
{
    M1Host590 *h = o->h120;
    uint32_t f = o->flags00;
    float m[4][4], d[4], p[4], up[4];
    float a;
    int k, fx;

    if (f & 0x400) {
        o->flags00 = f & ~0x400u;
        o->state40 = 0x32;
        o->f11C |= 0x400;
    } else if (f & 0x800) {
        o->flags00 = f & ~0x800u;
        o->state40 = 0xA;
        o->f11C |= 0x402;
    }
    if (o->state40 && 1.5f > o->f10) {
        o->f10 = m1_frameTime42C858 * 0.0500000007f + o->f10;
        if (o->f10 > 1.5f)
            o->f10 = 1.5f;
        sub_000A4870(o, o->f10);
    }
    switch (o->state40) {
    case 0:
        sub_001AD940(m[0]);
        sub_001AD8E0(m[0], m[0], o->f84);
        sub_00145AA0(m[0], m[0], m[0], 0.174532935f);
        sub_001ADBA0(d, m[2], -1.0f);
        sub_001AD7E0(d, d);
        sub_001ADBA0(o->v90, d, m1_frameRate42C85C * 100.0f);
        o->vA0[0] = 0.0f;
        o->vA0[1] = 0.0f;
        o->vA0[2] = 0.0f;
        o->vA0[3] = 1.0f;
        o->f100 = 3.0f;
        sub_000F5D40(o->vF0, o->v70);
        h->uF4 = 0x80000000u;
        h->u120 = 0x80000000u;
        sub_000A4870(o, 1.0f);
        o->f11C = 0;
        o->state40++;
        return;
    case 1:
        if (sub_001B2770(o->vF0, h->pos60) >= 80.0f)
            goto end;
        o->f100 -= m1_frameRate42C85C;
        if (0.0f >= o->f100)
            goto end;
        if (h->b128 & 0x1E)
            goto end;
        if (sub_00098090(o)) {
            o->state40 = 0x32;
            return;
        }
        goto any;
    case 0xA:
        a = o->f84 + 3.14159274f;
        o->f84 = a;
        if (a > 3.14159274f) {
            a = o->f84;
            do
                a -= 6.28318548f;
            while (a > 3.14159274f);
            o->f84 = a;
        }
        o->v90[1] = 0.0f;
        sub_001ADBA0(o->v90, o->v90, -2.0f);
        o->f100 = 3.0f;
        sub_000F5D40(o->vF0, g_playerObj->pos60);
        o->state40++;
        return;
    case 0xB:
        if (h->b128 & 0x1E)
            goto end;
        if (sub_001B2770(o->vF0, h->pos60) >= 80.0f)
            goto end;
        o->f100 -= m1_frameRate42C85C;
        if (0.0f >= o->f100)
            goto end;
        if (m1_EntTouchKinds098130(o))
            goto end;
any:
        if (!m1_EntTouchAny098230())
            return;
end:
        o->state40 = 0x32;
        return;
    case 0x32:
        o->f104 = 0.0f;
        o->flags00 &= 0xFFFFFB6Fu;
        o->v90[0] = 0.0f;
        o->v90[1] = 0.0f;
        o->v90[2] = 0.0f;
        o->v90[3] = 1.0f;
        aab_Attach36750(o->h120, 0);
        r6e_ActorShow(o, 0);
        sub_000494D0(0x24B, h->pos60, 0);
        o->state40++;
        return;
    case 0x33:
        if (!(o->f11C & 0x400) && !(o->f11C & 1) && sub_00097B20(o, 0))
            o->f11C |= 1;
        if ((o->f11C & 2) && sub_00145730(o->f104, 3)) {
            up[0] = 0.0f;
            up[1] = 0.0f;
            up[2] = 0.0f;
            up[3] = 1.0f;
            k = (sub_00171F10(h->i04, h->i08) != 0) + 10;
            fx = sub_000C46A0();
            sub_000F5D40(p, h->pos60);
            sub_000C4D30(h, k, 9.0f, fx, 6.75f, 0.416666627f, 3.0f, p, up, up);
        }
        o->f104 += m1_frameRate42C85C;
        if (o->f104 >= 1.0f)
            o->state40 = 0x63;
        return;
    case 0x63:
        sub_000A5440(o);
        return;
    }
}
