/* Area m1, file 591: Jack's launch-and-land sequence (0x000BFDE0). Names inferred. */
#include <stdint.h>
#include "m1_curve.h"

typedef struct M1Model591 { uint8_t unk00[0x60]; float pos60[4]; } M1Model591;
typedef struct M1Player591 {
    uint8_t  unk000[0xE0];
    int32_t  stepE0;                  /* +0x0E0 */
    uint8_t  unk0E4[4];
    float    timerE8;                 /* +0x0E8 */
    uint8_t  unk0EC[0x110 - 0xEC];
    float    vel110[3];               /* +0x110 */
    float    f11C;                    /* +0x11C */
    uint8_t  unk120[0x12C - 0x120];
    int32_t  anim12C;                 /* +0x12C */
    uint8_t  unk130[0x148 - 0x130];
    float    f148;                    /* +0x148 */
    uint8_t  unk14C[4];
    uint32_t flags150;                /* +0x150 */
    uint8_t  unk154[0x5B0 - 0x154];
    float    from5B0[4];              /* +0x5B0 launch point */
    float    to5C0[4];                /* +0x5C0 landing point */
    uint8_t  unk5D0[0x5F0 - 0x5D0];
    int32_t  snd5F0;                  /* +0x5F0 */
    uint8_t  unk5F4[0x600 - 0x5F4];
    int32_t  fx600;                   /* +0x600 */
    uint8_t  unk604[0xEF8 - 0x604];
    int32_t  iEF8;                    /* +0xEF8 */
    uint8_t  unkEFC[0xFA4 - 0xEFC];
    int32_t  iFA4;                    /* +0xFA4 */
    uint8_t  unkFA8[0xFD8 - 0xFA8];
    M1Model591 *model_FD8;            /* +0xFD8 */
} M1Player591;

/* 0x003ED9E0: the jump path: x curve, time, z and y curves, then three keys per curve */
typedef struct M1JackPath591 {
    M1Curve x;                        /* +0x00 */
    float   t;                        /* +0x1C */
    M1Curve z;                        /* +0x20 */
    M1Curve y;                        /* +0x3C */
    float   bufX[18], bufY[18], bufZ[18];   /* +0x58 */
} M1JackPath591;

extern M1JackPath591 m1_jackPath3ED9E0;
extern float m1_frameTime42C858;
extern void *g_42C8EC;
extern uint8_t abc_ring420EC0[];
int   m1_PlayerStop0BF740(M1Player591 *p);                 /* regargs: p=ESI */
void  m1_AimAt0CF330(M1Player591 *p, const float *at, float dist);
void  m1_ClearWordsC44E0(M1Player591 *p);
void  sub_000CA400(M1Player591 *p);
void  sub_000C9B20(float *v);
int   m1_ActReady0CF070(M1Player591 *p);
void  m1_SceneFade0D4C10(void *s);
void  m1_SceneCam0D45B0(void *s, int a, float b, float c);
int   sub_000494D0(int id, const float *pos, int k);
void  m1_SndStop048250(int h);
int   m1_FxDrop0D00A0(M1Player591 *p, int fx);
void  sub_000BC5D0(void);
void  sub_000BC5F0(void *o);
int   m1_ActHp0CF1A0(M1Player591 *p);
void  abc_SetStateB(M1Player591 *p, int s);

/* 0x000BFDE0: launch step. 0: stop, aim at the launch point (anim 0x2A); 1: with the
   jump flag play the take-off sound (anim 0x26), else after 60 units reset the camera
   and go to 6; 2: after 23 units step back; 3: lay x/z/y key paths from the model to
   the launch and landing points (apex 15 above the higher end, 60 units) and start
   the flight (anim 0x28); 4: fly along the path, after 24 units aim at the landing
   point, at 60 land (sound 0x2C, anim 0x29); 5: wait for flag 0x400080; 6: when ready
   tidy up and leave to state 6 (alive) or 1. */
void m1_JackLaunchBFDE0(M1Player591 *p)
{
    M1JackPath591 *j = &m1_jackPath3ED9E0;
    M1Model591 *m;
    float t;

    switch (p->stepE0) {
    case 0:
        if (m1_PlayerStop0BF740(p) < 0)
            return;
        p->flags150 |= 0x18000001;
        p->anim12C = 0x2A;
        m1_AimAt0CF330(p, p->from5B0, 8.0f);
        m1_ClearWordsC44E0(p);
        sub_000CA400(p);
        sub_000C9B20(p->from5B0);
        p->vel110[2] = 0.0f;
        p->vel110[1] = 0.0f;
        p->vel110[0] = 0.0f;
        break;
    case 1:
        if (p->iEF8) {
            p->flags150 |= 0x1000000;
            sub_000494D0(0x22, p->model_FD8->pos60, 0);
            p->iFA4 = 2;
            p->anim12C = 0x26;
            break;
        }
        p->vel110[2] = 0.0f;
        p->vel110[1] = 0.0f;
        p->vel110[0] = 0.0f;
        if (p->timerE8 < 60.0f)
            return;
        if (!m1_ActReady0CF070(p))
            return;
        m1_SceneFade0D4C10(g_42C8EC);
        m1_SceneCam0D45B0(g_42C8EC, 0, -1.0f, -1.0f);
        p->stepE0 = 6;
        p->anim12C = 0x2C;
        return;
    case 2:
        p->vel110[2] = 0.0f;
        p->vel110[1] = 0.0f;
        p->vel110[0] = 0.0f;
        if (p->timerE8 < 23.0f)
            return;
        p->vel110[1] = -1.0f;
        p->stepE0 = 3;
        return;
    case 3:
        if (!m1_ActReady0CF070(p))
            return;
        sub_00062050(&j->x, j->bufX, 3);
        j->x.t[0] = 0.0f;
        j->x.t[1] = 30.0f;
        j->x.t[2] = 60.0f;
        ((int32_t *)j->x.v)[0] = ((int32_t *)p->model_FD8->pos60)[0];
        ((int32_t *)j->x.v)[1] = ((int32_t *)p->from5B0)[0];
        ((int32_t *)j->x.v)[2] = ((int32_t *)p->to5C0)[0];
        sub_00061C50(&j->x, 3);
        sub_00062050(&j->z, j->bufZ, 3);
        j->z.t[0] = 0.0f;
        j->z.t[1] = 30.0f;
        j->z.t[2] = 60.0f;
        ((int32_t *)j->z.v)[0] = ((int32_t *)p->model_FD8->pos60)[2];
        ((int32_t *)j->z.v)[1] = ((int32_t *)p->from5B0)[2];
        ((int32_t *)j->z.v)[2] = ((int32_t *)p->to5C0)[2];
        sub_00061C50(&j->z, 3);
        sub_00062050(&j->y, j->bufY, 3);
        j->y.t[0] = 0.0f;
        j->y.t[1] = 30.0f;
        j->y.t[2] = 60.0f;
        ((int32_t *)j->y.v)[0] = ((int32_t *)p->model_FD8->pos60)[1];
        ((int32_t *)j->y.v)[2] = ((int32_t *)p->to5C0)[1];
        if (p->model_FD8->pos60[1] > p->to5C0[1])
            j->y.v[1] = p->model_FD8->pos60[1] + 15.0f;
        else
            j->y.v[1] = p->to5C0[1] + 15.0f;
        sub_00061C50(&j->y, 3);
        p->flags150 |= 0x2000000;
        p->vel110[2] = 0.0f;
        p->vel110[1] = 0.0f;
        p->vel110[0] = 0.0f;
        j->t = 0.0f;
        p->f11C = 1.0f;
        p->anim12C = 0x28;
        p->stepE0++;
        return;
    case 4:
        p->model_FD8->pos60[0] = sub_00062080(&j->x, j->t);
        p->model_FD8->pos60[2] = sub_00062080(&j->z, j->t);
        p->model_FD8->pos60[1] = sub_00062080(&j->y, j->t);
        p->f148 = 0.0f;
        t = m1_frameTime42C858 + j->t;
        j->t = t;
        if (t >= 60.0f) {
            p->flags150 &= 0xFDFFFFFFu;
            m1_SceneFade0D4C10(g_42C8EC);
            m1_SceneCam0D45B0(g_42C8EC, 0, -1.0f, -1.0f);
            sub_000494D0(0x2C, p->model_FD8->pos60, 0);
            m1_ClearWordsC44E0(p);
            p->flags150 &= 0xFDFFFFFFu;
            p->anim12C = 0x29;
            p->stepE0++;
            return;
        }
        if (t >= 24.0f)
            m1_AimAt0CF330(p, p->to5C0, 8.0f);
        return;
    case 5:
        if (!(p->flags150 & 0x400080))
            return;
        p->stepE0 = 6;
        p->anim12C = 0x54;
        return;
    case 6:
        if (!m1_ActReady0CF070(p))
            return;
        p->flags150 &= 0xEEFFFFBFu;
        if (p->snd5F0 >= 0) {
            m1_SndStop048250(p->snd5F0);
            p->snd5F0 = -1;
        }
        if (p->fx600)
            p->fx600 = m1_FxDrop0D00A0(p, p->fx600);
        sub_000BC5D0();
        m1_SceneFade0D4C10(g_42C8EC);
        m1_SceneCam0D45B0(g_42C8EC, 0, -1.0f, -1.0f);
        sub_000CA400(p);
        m1_ClearWordsC44E0(p);
        sub_000BC5F0(abc_ring420EC0);
        if (m1_ActHp0CF1A0(p) > 0)
            abc_SetStateB(p, 6);
        else
            abc_SetStateB(p, 1);
        return;
    default:
        return;
    }
    p->stepE0++;
    p->timerE8 = 0.0f;
}
