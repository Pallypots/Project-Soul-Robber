/* Area acb, file 4: boss intro / fight state step (0x000F2A60). Names inferred. */
#include "acb.h"

extern const float acb_tintFrom3189F8[4];        /* 0x003189F8 */
extern const float acb_tintTo318A08[4];          /* 0x00318A08 */
extern float       aec_fps42C964;                /* 0x0042C964 */
extern float       abc_frameUnits;               /* 0x0042C858 */
AcbBossComp *a1b_FindLink(AcbBoss *o, int kind);
float rfl_TableValue(int kind, int sub, int v);
void  r2d_PlayerPlace(void *p, const void *pos);
void  m2_NodeShow1D610(AcbBoss *o);
void  m1_FxTimer0F0660(void);
void  acb_RunState(void *ctx, AcbStateObj *o);
void  sub_000EF640(AcbBoss *o);
void  m1_GuardBossHit0F0750(AcbBoss *o);         /* o = EAX */
void  m1_ShakeOffsetEF520(AcbBoss *o);           /* o = EAX */
void  sub_000EEFB0(void);
void  acb_ResetBoss5C(void *o);
int   sub_000CF6C0(void);
uint32_t acb_SetFlags(AcbFlagObj *o, uint32_t bits);
uint32_t acb_ClearFlags(AcbFlagObj *o, uint32_t bits);
void  sub_001800F0(void);
float *a3c_ObjGet(void);
int   sub_001AEE90(void *inst, int a);
void  acb_Clear3F0A78(void);
int   acb_GetBoss50(void *o);
void  acb_SetBoss50(void *o, int v);

/* 0x000F2A60: per-frame step of the boss by its phase (component kind 5 +0x50):
   0 places the boss and Jack and shows it, 2 runs the fight, 3 fades the tint
   in over the intro clip and ends it, 4 and 5 finish back to phase 0. */
void acb_BossStepF2A60(AcbBoss *o)
{
    AcbBossComp *c;
    float v[4];
    float t;
    float *tint;

    a1b_FindLink(o, 0xD);
    c = a1b_FindLink(o, 5);
    if (!o || !c)
        return;
    switch (acb_GetBoss50(o)) {
    case 0:
        c->height58 = c->height54 = rfl_TableValue(o->kind04, o->sub08, 0);
        o->pos60[1] = -12.35f;
        o->pos60[0] = 0.0f;
        o->pos60[2] = 0.0f;
        o->pos60[3] = 1.0f;
        o->rot50[0] = 0.0f;
        o->rot50[1] = 0.0f;
        o->rot50[2] = 0.0f;
        v[0] = 0.0f;
        v[1] = 0.0f;
        v[2] = -50.0f;
        o->rot50[3] = 1.0f;
        v[3] = 1.0f;
        r2d_PlayerPlace(&g_stats, v);
        v[0] = 0.0f;
        v[1] = 0.0f;
        v[2] = 0.0f;
        v[3] = 1.0f;
        sub_000CF330(&g_stats, v, 8.0f);
        m2_NodeShow1D610(o);
        acb_SetBoss50(o, 2);
        break;
    case 2:
        m1_FxTimer0F0660();
        acb_RunState(o, (AcbStateObj *)c);
        sub_000EF640(o);
        m1_GuardBossHit0F0750(o);
        m1_ShakeOffsetEF520(o);
        sub_000EEFB0();
        acb_ResetBoss5C(o);
        if (c->modeDC == 1) {
            if (sub_000CF6C0() > 0)
                acb_ClearFlags((AcbFlagObj *)o, 1);
            else
                acb_SetFlags((AcbFlagObj *)o, 1);
        }
        sub_001800F0();
        break;
    case 3:
        t = c->timeE0 * aec_fps42C964 / (160.0f / abc_frameUnits);
        if (t > 1.0f)
            t = 1.0f;
        tint = a3c_ObjGet();
        tint[0] = (acb_tintTo318A08[0] - acb_tintFrom3189F8[0]) * t + acb_tintFrom3189F8[0];
        tint[1] = (acb_tintTo318A08[1] - acb_tintFrom3189F8[1]) * t + acb_tintFrom3189F8[1];
        tint[2] = (acb_tintTo318A08[2] - acb_tintFrom3189F8[2]) * t + acb_tintFrom3189F8[2];
        tint[3] = (acb_tintTo318A08[3] - acb_tintFrom3189F8[3]) * t + acb_tintFrom3189F8[3];
        c->timeE0 += a50_frameSeconds;
        if (o->anim30->cur08 == 0x1A && (sub_001AEE90(o->anim30->inst14, 0) & 2))
            acb_SetBoss50(o, 4);
        break;
    case 4:
        acb_Clear3F0A78();
        acb_SetBoss50(o, 5);
        break;
    case 5:
        acb_SetBoss50(o, 0);
        break;
    }
}

/* 0x000F8C50: apply the boss body's pending damage to the manager's health
 * (reporting it to 0x253D0); at zero health switch the trio mode (1 unless
 * hit flag 2); below half health clear the +0xAA word on all three actors. */
void acb_DamageTick0F8C50(void)
{
    AcbBossMgr *m = (AcbBossMgr *)sub_000FE3D0();
    int flags, dmg;

    if (sub_0019BE60(0x10000))
        return;
    flags = sub_000F3CB0(m->sub8C);
    dmg = (int)(__int64)sub_000F3C70(m->sub8C);
    sub_000F3C40(m->sub8C);
    m->f54 -= (float)dmg;
    if (dmg > 0)
        sub_000253D0(2, dmg);
    if (((AcbBossMgr *)sub_000FE3D0())->f54 <= 0.0f)
        m1_TrioMode0F71D0((flags & 2) ? 0 : 1);
    if (((AcbBossMgr *)sub_000FE3D0())->wAA == 0)
        return;
    if (m->f58 * 0.5f > ((AcbBossMgr *)sub_000FE3D0())->f54) {
        m->wAA = 0;
        ((AcbBossMgr *)sub_00100110())->wAA = 0;
        ((AcbBossMgr *)sub_000FBAF0())->wAA = 0;
    }
}

/* 0x0018F7B0: probe 120 units ahead of the 0x3F6128 actor's body (facing
 * -yaw - pi/2, wrapped above -pi); on a hit copy the hit point to out and
 * return 1, else 0. */
int acb_AimProbe18F7B0(float *out)
{
    float a;
    float end[4];
    float v[4];
    float pos[4];
    AcbBossMgr *m = (AcbBossMgr *)sub_00100110();
    void *pool;
    AcbHit *hit;

    sub_000F5D40(pos, m->sub8C->pos60);
    a = 0.0f - m->sub8C->yaw54 - 1.57079637f;
    if (-3.14159274f > a)
        a += 6.28318548f;
    v[0] = sub_001A3EE0(a);
    v[2] = sub_001A3ED0(a);
    v[3] = 0.0f;
    v[1] = 0.0f;
    sub_000F5D40(end, v);
    sub_001ADB60(end, end, 120.0f);
    sub_001ADAF0(end, end, pos);
    pool = sub_00080970();
    sub_000824F0(acb_scene42C8E4->coll54, pool, pos, end, 0, 0);
    hit = (AcbHit *)sub_00080CB0(pool, pos, end);
    if (hit) {
        sub_000F5D40(out, hit->pos40);
        return 1;
    }
    return 0;
}
