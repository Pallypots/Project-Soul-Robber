/* Area m1, file 687: player reset (0x000D1930). Names inferred. */
#include "abc.h"

/* The rig object at g_42C8EC as used here: its own part list at +0x3B0. */
typedef struct M1Rig687 { uint8_t unk000[0x3B0]; AbcModel *parts3B0; } M1Rig687;

/* Message sent to the old helper object (kind 45) and the fx record passed to
   the action's effect call. */
typedef struct M1Msg687 {
    int32_t kind00;
    int32_t i04, i08;
    float   f0C;
    float   v10[4];
    float   v20[4];
} M1Msg687;
typedef struct M1Fx687 { uint8_t unk00[4]; int32_t kind04; uint8_t unk08[0xE0 - 8]; } M1Fx687;

typedef struct M1FxRec687 { uint32_t flags00; uint8_t unk04[0xE0 - 4]; } M1FxRec687;
extern M1FxRec687 g_ac0_41E2A0[32];   /* 0x0041E2A0 fx records */
extern void *abc_ring420EC0;                    /* 0x00420EC0 */
void sub_000F5D40(void *d, const void *s);      /* 16-byte copy */
void sub_000EE010(int obj, M1Msg687 *m);
void sub_000C4B70(void *rec);
void m1_FxShotA0C5D20(AbcPlayer *p, AbcAction *a, M1Fx687 *fx, float *v, float *w);
void ac0_HitTarget0C5E70(AbcPlayer *p, AbcAction *a, M1Fx687 *fx, float *v, float *w);
void sub_000CA400(AbcPlayer *p);
void m1_SceneFade0D4C10(void *rig);
void sub_000D45B0(void *rig, int a, int b, float t);
void sub_000CA0E0(int a);
void sub_00033A40(void *a);
void sub_0001D4B0(void *a, int b);
void sub_000CCC50(AbcPlayer *p, int which);
void abc_ClearEC(void);
void m1_RingClear0BC5F0(void *ring);
void m3_FxPoolFreeC9310(void);
void a5b_ChansReset(void);
void sub_000CE970(void);
void sub_000CEF60(void);

/* Attached objects of each part follow the list's base position. */
static __forceinline void m1_PartsFollow687(AbcModel *list)
{
    AbcModel *n;
    for (n = list; n != 0; n = n->next3C)
        if ((n->flags0C & 1) && list->obj20 != 0)
            n->obj20->vD0 = list->v90;
}

/* 0x000D1930: reset the player: keep only some flags, send a release message
   to the helper object when in state 0x1E, end the current action's effect,
   stop the scene fade and effects, free the four sounds and the nine effect
   handles, reset motion vectors, both arm slots and the effect rings, and
   resync the attached objects of Jack's model and the rig. */
void sub_000D1930(AbcPlayer *p)
{
    float v[4];
    M1Msg687 m;
    M1Fx687 fx;
    int i, mode;

    p->flags150 &= 0x180030;
    p->i164 = 0;
    if (p->stateD8 == 0x1E && p->helperD5C != 0) {
        v[0] = 0.0f;
        v[1] = 0.0f;
        v[2] = 0.0f;
        v[3] = 1.0f;
        m.kind00 = 45;
        m.f0C = 0.0f;
        m.i08 = 0;
        m.i04 = 0;
        sub_000F5D40(m.v10, v);
        sub_000F5D40(m.v20, v);
        sub_000EE010(p->helperD5C, &m);
        p->helperD5C = 0;
    }
    if (p->actEFC != 0) {
        v[0] = 0.0f;
        v[1] = 0.0f;
        v[2] = 0.0f;
        v[3] = 1.0f;
        sub_000C4B70(&fx);
        fx.kind04 = 26;
        if (p->actEFC->kind04 != 12)
            m1_FxShotA0C5D20(p, p->actEFC, &fx, v, v);
        else
            ac0_HitTarget0C5E70(p, p->actEFC, &fx, v, v);
    }
    sub_000CA400(p);
    m1_SceneFade0D4C10(g_42C8EC);
    sub_000D45B0(g_42C8EC, 0, 0, -1.0f);
    sub_000CA0E0(0);
    sub_000D5620(0);
    for (i = 0; i < 32; i++)
        if ((g_ac0_41E2A0[i].flags00 & 1) && (g_ac0_41E2A0[i].flags00 & 6))
            sub_000C4B70(&g_ac0_41E2A0[i]);
    for (i = 0; i < 4; i++) {
        if (p->sfx5F0s[i] >= 0) {
            sub_00048250(p->sfx5F0s[i]);
            p->sfx5F0s[i] = -1;
        }
    }
    for (i = 0; i < 8; i++) {
        if (p->res600[i] != 0) {
            sub_00033A40(p->res600[i]);
            p->res600[i] = 0;
        }
    }
    if (p->res620 != 0) {
        sub_00033A40(p->res620);
        p->res620 = 0;
    }
    if (p->busy1B8 == 1) {
        sub_0001D4B0(p->modelFD8, 3);
        sub_0001D4B0(p->modelFD8, 4);
    }
    p->vel110[2] = 0.0f;
    p->vel110[1] = 0.0f;
    p->vel110[0] = 0.0f;
    p->pos10[2] = 0.0f;
    p->pos10[1] = 0.0f;
    p->pos10[0] = 0.0f;
    p->w11C = 1.0f;
    p->w1C = 1.0f;
    p->f148 = 0.0f;
    p->f14C = 0.0f;
    p->i158 = 0;
    p->f15C = 0.0f;
    p->f160 = 0.0f;
    sub_000CCC50(p, 0);
    sub_000CCC50(p, 1);
    abc_ClearEC();
    m1_RingClear0BC5F0(&abc_ring420EC0);
    m3_FxPoolFreeC9310();
    a5b_ChansReset();
    m1_PartsFollow687(p->modelFD8);
    m1_PartsFollow687(((M1Rig687 *)g_42C8EC)->parts3B0);
    mode = p->busy1B8;
    if (mode == 0 || mode == 1) {
        sub_000CE970();
        sub_000CEF60();
    }
}
