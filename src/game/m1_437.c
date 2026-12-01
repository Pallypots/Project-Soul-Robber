/* Area m1, file 437: stage boss hit handler (0x00107940). Names inferred. */
#include <stdint.h>
#include "m1_stagectl.h"

typedef struct M1Shake { int32_t unk0; int32_t mode4; int32_t unk8; int32_t alphaC; int32_t unk10; int32_t time14; } M1Shake;

M1StageComp *sub_0001D960(M1StageCtl *o, int kind);
float sub_000F3C70(M1StageCtl *o);                 /* damage taken */
int   sub_000F3CB0(M1StageCtl *o);                 /* hit flags */
int   sub_0019BE60(int bit);
void  sub_000253D0(int kind, int amount);
int   aab_Rand(void);
void  r2_EffectAtPart(void *a, int c, int id);
void  sub_000F3B00(M1StageCtl *o, int v);
void  sub_000F3B70(M1StageCtl *o, int v);
void  sub_000F3BB0(M1StageCtl *o, int v, float t);
M1Shake *sub_00039810(int n);
void  sub_000E63A0(int v);
void  r2d_StageClearModel(int model, int part);
void  m1_EvRun0E4050(int model, int part, int a, int b, int c);
void  r2d_StageModelSet(int model, int part, float t);
void  r2b_PlayHint(int v);
void  sub_000E0EA0(int v);
void  sub_000E8690(int a, int b);
void  m1_MenuSlide0E8920(int a, int b);
void  r2c_ReleaseKids(M1StageCtl *o);
void  r4c_FreeDynRecs(void);
void  r2d_StageStreamStop(M1StageCam *c);

/* 0x00107940: apply this frame's damage to the boss (unless paused or the camera is busy).
   While it has life left a heavy hit (flag 1) staggers it with one of two cries, a screen
   shake and a camera jolt. When the life runs out it plays the defeat: pose by hit kind,
   shake, stage model swap, hints and menus off, children released, camera reset and stream
   stopped. Returns 0 while paused, else 1. regargs: o=ESI. */
int m1_BossHit107940(M1StageCtl *o)
{
    M1StageComp *c = sub_0001D960(o, 5);
    int dmg = (int)(unsigned int)sub_000F3C70(o);
    int hit = sub_000F3CB0(o);
    M1Shake *s;
    float t;
    volatile int odd;
    if (sub_0019BE60(0x10000))
        return 0;
    if (!hit || c->cam64->busy99C)
        return 1;
    c->life54 -= (float)dmg;
    sub_000253D0(2, dmg);
    if (c->life54 > 0.0f) {
        if (!(hit & 1))
            return 1;
        sub_000F3B00(o, 4);
        odd = aab_Rand() % 2;
        r2_EffectAtPart(o, 0, odd ? 0x1fa : 0x205);
        sub_000F3BB0(o, 2, 0.5f);
        s = sub_00039810(1);
        s->mode4 = 0;
        s->alphaC = 0xff;
        s->time14 = 0xa;
        c->shakeD0 = 2.7f;
        c->shakeD4 = 1.5f;
        return 1;
    }
    sub_000E63A0(6);
    if (hit & 1)
        t = 8.0f;
    else if (hit & 2)
        t = 6.5f;
    else
        t = 0.0f;
    sub_000F3B70(o, 3);
    sub_000F3BB0(o, 1, t);
    sub_000F3B00(o, 0xd);
    s = sub_00039810(1);
    s->mode4 = 3;
    s->alphaC = 0xff;
    s->time14 = 0xa;
    r2d_StageClearModel(o->model04, o->part08);
    m1_EvRun0E4050(o->model04, o->part08, 0x14, 0, 0);
    r2d_StageModelSet(o->model04, o->part08, 0.1f);
    r2b_PlayHint(0);
    sub_000E0EA0(0);
    sub_000E8690(0, 0);
    m1_MenuSlide0E8920(0, 0);
    r2c_ReleaseKids(o);
    r4c_FreeDynRecs();
    c->shakeD0 = 3.0f;
    c->shakeD4 = 3.0f;
    c->stepE0 = 0;
    c->timeE4 = 0.0f;
    r2d_StageStreamStop(c->cam64);
    return 1;
}
