/* Area m1, file 519: mini-boss wander turn (register-argument callers per docs/verification.md). Names inferred. */
#include <stdint.h>
#include <xmmintrin.h>
#include "m1_minboss.h"

typedef struct M1MinBossCam519 { float v[5]; } M1MinBossCam519;    /* 20 bytes: x, y, z, ?, range */

typedef struct M1MbWalk519 {
    uint8_t  unk000[0x54];
    float    life54;                  /* +0x054 */
    uint8_t  unk058[0x64 - 0x58];
    int32_t  stream64;                /* +0x064 */
    uint8_t  unk068[0xC8 - 0x68];
    M1MinBoss *partC8;                /* +0x0C8 */
    uint8_t  unk0CC[0xD4 - 0xCC];
    int32_t  kindD4;                  /* +0x0D4 */
    uint8_t  unk0D8[0x188 - 0xD8];
    float    wait188;                 /* +0x188 */
    float    turn18C;                 /* +0x18C */
} M1MbWalk519;

extern float m1_frameRate42C85C;
extern float m1_fps42C964;
extern float m1_turnLim319AE0;
extern M1MinBossCam519 m1_minBossCam319D28[];
extern uint8_t g_stats[];
extern uint8_t m1_snd3E1270[];
void *sub_0001D960(void *o, int32_t slot);
float sub_001A3F50(float x);
__m128 sub_0010A140(M1MinBoss *o, const float *p);   /* regargs: o=ESI p=EAX; signed yaw to p in XMM0 */
int   sub_001C7EE1(void);
void  sub_000E63A0(int v);
void  sub_000F3D10(void *o, void *fx, int32_t k);
void  sub_000F3B70(void *o, int32_t k);
void  sub_000F3B00(void *o, int32_t f);
void  sub_000F3BB0(void *o, int v, float t);
void  sub_000E0E40(int v);
void  sub_000E0EA0(int v);
void  sub_000E8690(int a, int b);
void  sub_000E8920(int a, int b);
void  sub_000E3BA0(int v);
void  PlayerObj_SetFlags(void *p, int a, int b);
void  sub_000CFF90(void *p, int a, float t);
void  r2d_StageClearModel(int model, int part);
void  m1_EvRun0E4050(int model, int part, int a, int b, int c);
void  sub_0010D2B0(M1MinBoss *o, int id);            /* regargs: o=EAX */
void  sub_00019000(void *snd, int v);
void  sub_000BCA50(int v);

/* 0x00110A00: mini-boss wander: when the wait runs out, pick a new heading towards the kind's point with a random
   spread that narrows with distance, a new wait of 0.5..3 s and a turn rate clamped to +-0.5 degree per frame;
   turn, keep on the ground, and once life is gone end the fight (kind 1: the boss-clear sequence, others: the
   normal clear with sound). Hangs on nothing; returns on a null object or component. */
void m1_MbWander110A00(M1MinBoss *o, M1MbWalk519 *c)
{
    float dz, dx, yaw, v, lim;
    int n;
    sub_0001D960(o, 0xD);
    if (!o || !c)
        return;
    c->wait188 = c->wait188 - m1_frameRate42C85C;
    if (0.0f >= c->wait188) {
        dz = m1_minBossCam319D28[c->kindD4].v[2] - o->pos60[2];
        dx = m1_minBossCam319D28[c->kindD4].v[0] - o->pos60[0];
        n = (int)(360.0f - sub_001A3F50(dz * dz + dx * dx) / m1_minBossCam319D28[c->kindD4].v[4] * 180.0f);
        yaw = _mm_cvtss_f32(sub_0010A140(o, m1_minBossCam319D28[c->kindD4].v));
        yaw = yaw + (float)(sub_001C7EE1() % n - n / 2) * 3.14159274f * 0.00555555569f;
        c->wait188 = (float)sub_001C7EE1() * 3.05185094e-05f * 2.5f + 0.5f;
        lim = m1_turnLim319AE0;
        v = yaw / (c->wait188 * m1_fps42C964);
        c->turn18C = v;
        if (v >= lim)
            c->turn18C = lim;
        if (0.0f - lim >= c->turn18C)
            c->turn18C = 0.0f - lim;
    }
    o->rot50[1] = o->rot50[1] + c->turn18C;
    o->pos60[1] = 0.0f;
    if (!(0.0f >= c->life54))
        return;
    if (o->part08 == 1) {
        sub_000E63A0(6);
        sub_000F3D10(o, sub_0001D960(o, 5), 0);
        sub_000F3B70(o, 3);
        sub_000F3B00(o, 0xD);
        sub_000F3B00(c->partC8, 0xD);
        sub_000F3BB0(o, 1, 0.8f);
        sub_000E0E40(0);
        sub_000E0EA0(0);
        sub_000E8690(0, 0);
        sub_000E8920(0, 0);
        sub_000E3BA0(c->stream64);
        PlayerObj_SetFlags(g_stats, 2, 0);
        sub_000CFF90(g_stats, 1, 36000.0f);
        r2d_StageClearModel(o->model04, o->part08);
        m1_EvRun0E4050(o->model04, o->part08, 0x15, 0, 0);
        sub_0010D2B0(o, 0x1EF);
        return;
    }
    sub_000F3D10(o, sub_0001D960(o, 5), 0);
    sub_000F3B70(o, 3);
    sub_000F3B00(o, 0xD);
    sub_000F3B00(c->partC8, 0xD);
    r2d_StageClearModel(o->model04, o->part08);
    m1_EvRun0E4050(o->model04, o->part08, 0x30, 0, 0);
    sub_00019000(m1_snd3E1270, 1);
    sub_000BCA50(0);
}
