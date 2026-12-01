/* Area acb, group 3: small globals and helpers 0x000E0230-0x000E3380. Names inferred. */
#include "acb.h"

/* 0x000E0230: field +4 of record i in the 32-byte table. */
int acb_TableGet4(int i) { return ((AcbRec32 *)g_acb_table)[i].v04; }
/* 0x000E0250: table header field +0x58. */
int acb_TableGet58(void) { return ((AcbTableHdr *)g_acb_table)->v58; }
/* 0x000E03C0: global 0x003EDD24. */
int acb_Get3EDD24(void) { return g_acb_3EDD24; }
/* 0x000E03D0: global 0x003EDD38. */
int acb_Get3EDD38(void) { return g_acb_3EDD38; }
/* 0x000E0630: clear globals 0x003F0748/0x003F074C. */
void acb_Clear3F0748(void) { g_acb_3F0748 = 0; g_acb_3F074C = 0; }
/* 0x000E0770: address of global 0x003F0758. */
int *acb_Addr3F0758(void) { return &g_acb_3F0758; }
/* 0x000E0780: clear global 0x003F0A78. */
void acb_Clear3F0A78(void) { g_acb_3F0A78 = 0; }
/* 0x000E1040: mark the object's +0x30 target with -1. */
void acb_ClearTarget30(AcbObj30 *o) { if (o) o->t30->v08 = -1; }
/* 0x000E3370: global 0x003F0A78. */
int acb_Get3F0A78(void) { return g_acb_3F0A78; }
/* 0x000E3380: global 0x003F0A7C. */
int acb_Get3F0A7C(void) { return g_acb_3F0A7C; }

extern float m1_camOff318DB8[4];         /* 0x00318DB8 */
void r2c_BossDefeat(void);
void r2c_BossAnimIfActive(int anim);
void m1_PowerAdd0CAE20(void *p, float add);
void sub_000F3F90(int v);
void rbj_VecAdd(float *d, const float *a, const float *b);
void sub_000A9140(int a, int b, const float *pos, const float *dir);
int  aab_Attach36750(void *o, int motion);
void sub_000C75E0(void *o);
typedef struct AcbBossMsg { int32_t kind00; } AcbBossMsg;

/* 0x000F4E90: boss manager reaction to message m for object o (none once the manager is
   in mode 2). Kind 14: in phase 1 ends the boss (defeat when its flag is 1, animation 0x1B
   while set) and moves to phase 2; in phase 0 drains the power and ends the round; phase
   3 moves to 2; not in battle mode it drains the power. Kind 15 in phase 2 of battle mode
   raises the timer and drops a marker below the body. Kinds 26-28 drop back to phase 0
   (animation 0x1D in battle mode). Kind 34 starts motion 2 once; kind 32 runs 0xC75E0.
   Returns 1 when handled. */
int acb_BossMsg0F4E90(void *o, AcbBossMsg *m)
{
    AcbBossMgr *g = g_acb_bossMgr;
    int mode = g->v104;
    float dir[4];
    float at[4];
    if (mode == 2)
        return 0;
    switch (m->kind00) {
    case 14:
        if (g->v100 == 1) {
            if (g->phase108 == 1) {
                if (g->wA8 == 1)
                    r2c_BossDefeat();
                if (g->wA8 != 0)
                    r2c_BossAnimIfActive(0x1b);
                g->phase108 = 2;
                g->t10C = 0.0f;
                return 1;
            }
            if (g->phase108 == 0) {
                m1_PowerAdd0CAE20(&g_stats, -10000.0f);
                sub_000F3F90(2);
                return 0;
            }
            if (g->phase108 == 3) {
                g->phase108 = 2;
                return 1;
            }
            break;
        }
        m1_PowerAdd0CAE20(&g_stats, -10000.0f);
        return 0;
    case 15:
        if (g->wA8 == 0)
            return 1;
        if (g->v100 == 1 && g->phase108 == 2) {
            dir[0] = 0.0f;
            dir[2] = 0.0f;
            dir[3] = 0.0f;
            dir[1] = -1.0f;
            if (mode == 0)
                g->t10C += 0.45f;
            else
                g->t10C += 0.3f;
            rbj_VecAdd(at, g->sub8C->pos60, m1_camOff318DB8);
            sub_000A9140(1, 1, at, dir);
        }
        return 1;
    case 26: case 27: case 28:
        if (!g->phase108)
            break;
        if (g->v100 == 1)
            r2c_BossAnimIfActive(0x1d);
        g->phase108 = 0;
        break;
    case 34:
        g->fB4 = 0.8f;
        if (!g->motion90)
            g->motion90 = aab_Attach36750(o, 2);
        break;
    case 32:
        sub_000C75E0(o);
        break;
    }
    return 0;
}
