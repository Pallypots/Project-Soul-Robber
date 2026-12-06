/* Area m1, file 643: guard-from-front check (0x001424A0). Names inferred. */
#include <stdint.h>

typedef struct M1GuardW643 { uint8_t unk00[4]; uint32_t flags04; } M1GuardW643;
typedef struct M1Guard643 {
    uint8_t  unk000[0x20];
    uint8_t  b20;           /* +0x20 */
    uint8_t  unk21;
    uint8_t  b22;           /* +0x22 */
    uint8_t  unk23[0x50 - 0x23];
    int32_t  state50;       /* +0x50 */
    uint8_t  unk54[4];
    int32_t  f58;           /* +0x58 */
    uint8_t  unk5C[0x278 - 0x5C];
    M1GuardW643 *w278;      /* +0x278 */
} M1Guard643;
typedef struct M1Src643 { uint8_t unk00[8]; int32_t kind08; uint8_t unk0C[0x48]; float yaw54; uint8_t unk58[8]; float pos60[4]; } M1Src643;
typedef struct M1Msg643 { int32_t kind00; uint8_t unk04[0x1C]; float pos20[4]; } M1Msg643;
extern M1Src643 *g_playerObj;           /* 0x00420E98 */
void  r4e_MatIdentity(float (*m)[4]);
void  sub_001AD8E0(float (*d)[4], float (*s)[4], float a);
void  m1_VecXform1AD9B0(float *d, float (*m)[4], const float *v);
float sub_001AD9D0(const float *a, const float *b);
void  sub_000F5D40(void *d, const void *s);

/* 0x001424A0: whether guard g blocks hit message m from source s: not for
   source kind 0x10, guard states 9, 10 and 0x19, or state 8 while flagged;
   it needs guard flag bit 0 (or bit 0 of +0x22 without 0x40000000); the hit
   direction (from the player for kind 5, else the message's) must come from
   in front of s's facing, and only kinds 1-11, 14 and 29-32 can be blocked.
   regargs: g=EAX s=ESI m=EDI. */
int m1_GuardFront1424A0(M1Guard643 *g, M1Src643 *s, M1Msg643 *m)
{
    float fwd[4], d[4], mtx[4][4];
    uint32_t f;

    if (s->kind08 == 0x10)
        return 0;
    if (g->state50 == 9 || g->state50 == 10 || g->state50 == 0x19)
        return 0;
    if (g->state50 == 8 && ((g->b20 & 1) || g->f58 == 1))
        return 0;
    f = g->w278->flags04;
    if (!(f & 1)) {
        if (!(g->b22 & 1))
            return 0;
        if (f & 0x40000000)
            return 0;
    }
    fwd[0] = 0.0f;
    fwd[1] = 0.0f;
    fwd[2] = -1.0f;
    fwd[3] = 0.0f;
    r4e_MatIdentity(mtx);
    sub_001AD8E0(mtx, mtx, s->yaw54);
    m1_VecXform1AD9B0(fwd, mtx, fwd);
    if (m->kind00 == 5) {
        d[0] = s->pos60[0] - g_playerObj->pos60[0];
        d[1] = s->pos60[1] - g_playerObj->pos60[1];
        d[2] = s->pos60[2] - g_playerObj->pos60[2];
        d[3] = s->pos60[3];
    } else {
        sub_000F5D40(d, m->pos20);
    }
    if (sub_001AD9D0(fwd, d) >= 0.0f)
        return 0;
    switch (m->kind00) {
    case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 10: case 11:
    case 14: case 29: case 30: case 31: case 32:
        return 1;
    }
    return 0;
}
