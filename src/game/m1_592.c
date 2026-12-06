/* Area m1, file 592: Jack's climb-out sequence (0x000BF810). Names inferred. */
#include <stdint.h>

typedef struct M1Model592 { uint8_t unk00[0x60]; float pos60[4]; } M1Model592;
typedef struct M1Player592 {
    uint8_t  unk000[0x10];
    float    v10[4];                  /* +0x010 */
    uint8_t  unk020[0xE0 - 0x20];
    int32_t  stepE0;                  /* +0x0E0 */
    uint8_t  unk0E4[4];
    float    timerE8;                 /* +0x0E8 */
    uint8_t  unk0EC[0xFC - 0xEC];
    float    fFC;                     /* +0x0FC */
    uint8_t  unk100[0x110 - 0x100];
    float    vel110[3];               /* +0x110 */
    uint8_t  unk11C[0x128 - 0x11C];
    int32_t  animNow128;              /* +0x128 */
    int32_t  anim12C;                 /* +0x12C */
    uint8_t  unk130[0x148 - 0x130];
    float    f148;                    /* +0x148 */
    uint8_t  unk14C[4];
    uint32_t flags150;                /* +0x150 */
    uint8_t  unk154[0x5B0 - 0x154];
    float    from5B0[4];              /* +0x5B0 */
    float    to5C0[4];                /* +0x5C0 */
    float    v5D0[4];                 /* +0x5D0 */
    uint8_t  unk5E0[0x5F0 - 0x5E0];
    int32_t  snd5F0;                  /* +0x5F0 */
    uint8_t  unk5F4[0x600 - 0x5F4];
    int32_t  fx600;                   /* +0x600 */
    uint8_t  unk604[0xEF8 - 0x604];
    int32_t  iEF8;                    /* +0xEF8 */
    uint8_t  unkEFC[0xFA4 - 0xEFC];
    int32_t  iFA4;                    /* +0xFA4 */
    uint8_t  unkFA8[0xFD8 - 0xFA8];
    M1Model592 *model_FD8;            /* +0xFD8 */
} M1Player592;

extern void *g_42C8EC;
extern uint8_t abc_ring420EC0[];
int   m1_PlayerStop0BF740(M1Player592 *p);                 /* regargs: p=ESI */
void  m1_AimAt0CF330(M1Player592 *p, const float *at, float dist);
void  m1_ClearWordsC44E0(M1Player592 *p);
void  sub_000CA400(M1Player592 *p);
void  sub_000C9B20(float *v);
int   m1_ActReady0CF070(M1Player592 *p);
void  m1_SceneFade0D4C10(void *s);
void  m1_SceneCam0D45B0(void *s, int a, float b, float c);
int   sub_000494D0(int id, const float *pos, int k);
void  m1_SndStop048250(int h);
int   m1_FxDrop0D00A0(M1Player592 *p, int fx);
void  sub_000BC5D0(void);
void  sub_000BC5F0(void *o);
int   m1_ActHp0CF1A0(M1Player592 *p);
void  abc_SetStateB(M1Player592 *p, int s);
void  sub_000CFF90(M1Player592 *p, int a, float k);
void  sub_000CBD60(M1Player592 *p);
int   sub_000CBEB0(M1Player592 *p);
void  m1_AimAtTargetCBE20(M1Player592 *p);
int   sub_000CBF10(M1Player592 *p);
void  sub_000F5D40(float *d, const float *s);
void  sub_00082A30(float *vel, const float *v, const float *n);

/* 0x000BF810: climb-out step. 0: stop and aim at the start point (anim 0x2A); 1: with
   the climb flag start (sound 0x22, anim 0x2D), else after 60 units reset the camera
   and go to 6; 2: hold for 32 units; 3: climb until 0xCBEB0 reports the top (stop,
   aim at the end point, anim 0x2F) while sliding along the wall; 4: pull up until
   0xCBF10 reports done (anim 0x85, landing sound 0x2C); 5: wait for flag 0x400080
   (anim 0x54); 6: tidy up and leave to state 7 (alive) or 1. While anim 0x85 plays
   the grunt (0x73) repeats every 4 units. */
void m1_JackClimbBF810(M1Player592 *p)
{
    float v[4];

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
        goto next;
    case 1:
        if (p->iEF8) {
            p->flags150 |= 0x1000000;
            sub_000494D0(0x22, p->model_FD8->pos60, 0);
            p->iFA4 = 2;
            p->anim12C = 0x2D;
next:
            p->stepE0++;
            p->timerE8 = 0.0f;
            break;
        }
        p->vel110[2] = 0.0f;
        p->vel110[1] = 0.0f;
        p->vel110[0] = 0.0f;
        if (!(p->timerE8 >= 60.0f))
            break;
        if (!m1_ActReady0CF070(p))
            break;
        m1_SceneFade0D4C10(g_42C8EC);
        m1_SceneCam0D45B0(g_42C8EC, 0, -1.0f, -1.0f);
        p->anim12C = 0x2C;
        p->stepE0 = 6;
        break;
    case 2:
        p->vel110[2] = 0.0f;
        p->vel110[1] = 0.0f;
        p->vel110[0] = 0.0f;
        sub_000CFF90(p, 1, 2.0f);
        p->f148 = 0.0f;
        if (p->timerE8 > 32.0f) {
            sub_000CBD60(p);
            p->stepE0++;
        }
        break;
    case 3:
        sub_000CFF90(p, 1, 2.0f);
        if (m1_ActReady0CF070(p) && p->animNow128 != 0x2E)
            p->anim12C = 0x2E;
        p->f148 = 0.0f;
        if (sub_000CBEB0(p) > 0) {
            v[2] = 0.0f;
            v[0] = 0.0f;
            v[1] = 0.0f;
            v[3] = 1.0f;
            sub_000F5D40(p->v10, v);
            sub_000F5D40(p->vel110, v);
            m1_AimAt0CF330(p, p->to5C0, 8.0f);
            m1_AimAtTargetCBE20(p);
            p->vel110[1] = -0.800000012f;
            p->anim12C = 0x2F;
            p->stepE0++;
            break;
        }
        v[2] = 0.0f;
        v[0] = 0.0f;
        v[3] = 1.0f;
        v[1] = p->fFC * -1.0f;
        sub_00082A30(p->vel110, v, p->v5D0);
        break;
    case 4:
        sub_000CFF90(p, 1, 2.0f);
        if (m1_ActReady0CF070(p) && p->animNow128 != 0x85)
            p->anim12C = 0x85;
        if (sub_000CBF10(p) > 0) {
            v[2] = 0.0f;
            v[0] = 0.0f;
            v[1] = 0.0f;
            v[3] = 1.0f;
            m1_SceneFade0D4C10(g_42C8EC);
            m1_SceneCam0D45B0(g_42C8EC, 0, -1.0f, -1.0f);
            sub_000CA400(p);
            sub_000494D0(0x2C, p->model_FD8->pos60, 0);
            m1_ClearWordsC44E0(p);
            sub_000F5D40(p->vel110, v);
            if (!(p->flags150 & 0x400080))
                p->vel110[1] = -0.800000012f;
            p->stepE0++;
            break;
        }
        v[2] = 0.0f;
        v[0] = 0.0f;
        v[3] = 1.0f;
        v[1] = p->fFC * -1.0f;
        sub_00082A30(p->vel110, v, p->v5D0);
        p->vel110[1] = -1.20000005f;
        break;
    case 5:
        sub_000CFF90(p, 1, 2.0f);
        if (p->flags150 & 0x400080) {
            v[0] = 0.0f;
            v[1] = 0.0f;
            v[2] = 0.0f;
            v[3] = 1.0f;
            sub_000F5D40(p->vel110, v);
            p->stepE0++;
            p->anim12C = 0x54;
            break;
        }
        if (!m1_ActReady0CF070(p))
            break;
        if (p->animNow128 != 0x85)
            p->anim12C = 0x85;
        break;
    case 6:
        sub_000CFF90(p, 1, 2.0f);
        if (!m1_ActReady0CF070(p))
            break;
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
        abc_SetStateB(p, m1_ActHp0CF1A0(p) > 0 ? 7 : 1);
        break;
    }
    if (p->animNow128 == 0x85 && p->timerE8 > 4.0f) {
        sub_000494D0(0x73, p->model_FD8->pos60, 1);
        p->timerE8 = 0.0f;
    }
}
