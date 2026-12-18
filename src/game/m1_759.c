/* Area m1, file 759: boss reaction pick (0x00173710) and direction from angles (0x0003D2A0). Names inferred. */
#include <stdint.h>

typedef struct M1Bo759 {
    uint8_t _0[8]; int32_t kind; uint8_t _c[4]; uint32_t flags; uint8_t _14[0x30 - 0x14];
    uint8_t *res30; uint8_t _34[0x54 - 0x34]; float f54; uint8_t _58[8]; float pos[4];
} M1Bo759;
typedef struct M1Bs759 {
    uint8_t _0[0x50]; int32_t move; float f54; uint8_t _58[4]; uint32_t f5c; int32_t clip;
    uint8_t _64[0x74 - 0x64]; float at[4]; uint8_t _84[0xB8 - 0x84]; int32_t busy;
} M1Bs759;
typedef struct M1Clip759 { uint8_t _0[0x10]; float len; } M1Clip759;

extern uint8_t *g_playerObj;
extern float    m1_frameTime42C858;
double     sub_00113290d(M1Bo759 *o, const float *p);   /* 0x113290; value used on x87 */
double     sub_001B2770d(const float *a, const float *b);
void       m1_PlayClip172C90(M1Bs759 *s, int k);         /* regargs: s=EAX k=EDI */
M1Clip759 *sub_00083120(void *res, int clip);
void       sub_001AEDD0(void *h, float t);

/* 0x00173710: pick the reaction move for hit kind o->kind: kinds 0x10..0x14 just set
   move 1; kind 10 plays clip 8 or 7 by side; kind 0x17 picks by the current clip (move
   2, 5, 8 or 6, playing clip 0xF, 8 or 3, and for moves 5 and up also sets the clip
   length); kind 7 sets move 2 at clip 0xE else 1; kind 9 with flag 0x1000 plays clip
   0xA; others clip 3. Always resets the turn speed to 3 degrees a frame unit. */
void m1_BossReact173710(M1Bo759 *o, M1Bs759 *s)
{
    int k;
    M1Clip759 *c;
    volatile int kv;
    volatile float two = 2.0f;            /* keeps len * 2 a multiply */

    o->flags |= 4;
    kv = o->kind;                         /* volatile keeps both range tests */
    if (kv >= 0x10 && kv <= 0x14) {
        s->move = 1;
        return;
    }
    s->busy = 1;
    k = -1;
    if (o->kind == 10) {
        if (sub_00113290d(o, (float *)(g_playerObj + 0x60)) > 0.0f)
            k = 8;
        else
            k = 7;
        goto play;
    }
    if (o->kind == 0x17) {
        switch (s->clip) {
        case 14:
            k = 0xF;
        case 15:
            s->move = 2;
            break;
        case 6:
        case 7:
            k = 8;
        case 8:
            s->move = 5;
            break;
        case 1:
        case 3:
            k = 3;
            if (sub_001B2770d(o->pos, s->at) == 0.0f) {
                s->move = 8;
            } else {
                o->f54 -= 0.1f;
                s->move = 6;
            }
            break;
        default:
            s->move = 1;
            break;
        }
        s->busy = 0;
        if (k < 0)
            goto done;
    play:
        m1_PlayClip172C90(s, k);
        if (o->kind == 0x17 && s->move >= 5) {
            c = sub_00083120(o->res30, s->clip);
            sub_001AEDD0(*(void **)(o->res30 + 0x14), c->len * two);
        }
        goto done;
    }
    if (o->kind == 7) {
        s->busy = 0;
        s->move = (s->clip == 0xE) + 1;
        goto done;
    }
    if (o->kind == 9 && (s->f5c & 0x1000))
        k = 0xA;
    else
        k = 3;
    goto play;
done:
    s->f54 = m1_frameTime42C858 * 0.0523598790f;
}

void sub_000F5D40(float *d, const void *s);
void sub_001AD940(float *m);                               /* identity */
void sub_001AD8B0(float *d, const float *m, float a);      /* rotate about x */
void sub_001AD8E0(float *d, const float *m, float a);      /* rotate about y */
void m1_VecXform1AD9B0(float *d, const float *m, const float *v);

/* 0x0003D2A0 (input o=EAX, written as a parameter): direction from the two angles (in
   degrees) at o+0x10: rotate the +z axis by angle 0 about x, then angle 1 about y. */
void m1_DirFromAngles03D2A0(uint8_t *o, float *out)
{
    float v[4];
    float z[4];
    float m[16];

    z[0] = 0.0f;
    z[1] = 0.0f;
    z[2] = 1.0f;
    z[3] = 1.0f;
    sub_000F5D40(v, o + 0x10);
    v[2] = 0.0f;
    v[3] = 1.0f;
    v[0] = (float)((double)v[0] * 3.14159274f * 0.00555555569f);   /* x87 like the original */
    v[1] = (float)((double)v[1] * 3.14159274f * 0.00555555569f);
    sub_001AD940(m);
    sub_001AD8B0(m, m, v[0]);
    sub_001AD8E0(m, m, v[1]);
    m1_VecXform1AD9B0(out, m, z);
}
