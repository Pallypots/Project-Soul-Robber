/* Area m1, file 696: player charge sequence (0xBED10). Names inferred. */
#include <stdint.h>

/* Per-file view of the player block (same layout as M1Player536 in m1_536.c). */
typedef struct M1MotRec696 { uint8_t unk00[0x10]; float len10; } M1MotRec696;
typedef struct M1Anim696 { uint8_t unk00[8]; int32_t move08; uint8_t unk0C[8]; void *clip14; } M1Anim696;
typedef struct M1Model696 { uint8_t unk00[0x30]; M1Anim696 *anim30; uint8_t unk34[0x2C]; float pos60[4]; } M1Model696;
typedef struct M1Player696 {
    uint8_t  unk000[0xE0];
    int32_t  stepE0;                  /* +0x0E0 */
    uint8_t  unk0E4[0x110 - 0xE4];
    float    vel110[3];               /* +0x110 */
    uint8_t  unk11C[0x12C - 0x11C];
    int32_t  anim12C;                 /* +0x12C */
    uint8_t  unk130[0x150 - 0x130];
    uint32_t flags150;                /* +0x150 */
    uint8_t  unk154[0x5F0 - 0x154];
    int32_t  snd5F0;                  /* +0x5F0 charge sound, -1 none */
    uint8_t  unk5F4[0x60C - 0x5F4];
    void    *fx60C;                   /* +0x60C charge effect */
    uint8_t  unk610[0xD48 - 0x610];
    float    timeD48;                 /* +0xD48 charge time left */
    uint8_t  unkD4C[0xFD8 - 0xD4C];
    M1Model696 *model_FD8;            /* +0xFD8 */
} M1Player696;

extern float m1_frameTime42C858;
int   m1_ActReady0CF070(M1Player696 *p);
void  sub_000CA600(M1Player696 *p);
int   m1_ActHp0CF1A0(M1Player696 *p);
int   abc_SetStateB(M1Player696 *p, int mode);
void  m1_StickClearCCC50(M1Player696 *p, int k);
int   sub_000CCCE0(M1Player696 *p, int k);
void  sub_000CFF90(M1Player696 *p, int k, float t);
void *m1_FxMake0D0030(M1Player696 *p, int id);
void *m1_FxDrop0D00A0(M1Player696 *p, void *fx);
void  sub_000CEE40(int a, int b);
int   sub_000494D0(int id, const float *pos, int k);
void  m1_SndStop048250(int h);
M1MotRec696 *sub_00083120(M1Anim696 *a, int move);
int   sub_001AEDD0(void *clip, float len);

/* 0x000BED10: player charge. Step 0 starts it (flags, stick clear, 0xCFF90
   with 20, effect 0x34, sound 0x17 and sound 0x82 at Jack, anim 0x5D).
   Step 1 counts the charge time down (three times as fast with the clip at
   four times its length while 0xCCCE0 holds); at 0 it plays anim 0x5E,
   drops the effect and sound and restores the clip length. Step 2 waits
   until ready and leaves to mode 7 (hp left) or 1. */
void m1_PlayerChargeBED10(M1Player696 *p)
{
    M1Anim696 *a;
    M1MotRec696 *m;
    int volatile r;             /* keeps the duplicate calls apart */
    float volatile two = 2.0f;  /* keeps x*2 a multiply */

    p->vel110[2] = 0.0f;
    p->vel110[1] = 0.0f;
    p->vel110[0] = 0.0f;
    switch (p->stepE0) {
    case 0:
        p->flags150 = (p->flags150 & ~0x10000u) | 0x28022001u;
        m1_StickClearCCC50(p, 0);
        sub_000CFF90(p, 1, 20.0f);
        p->fx60C = m1_FxMake0D0030(p, 0x34);
        p->snd5F0 = sub_000494D0(0x17, p->model_FD8->pos60, 1);
        sub_000CEE40(1, 1);
        sub_000494D0(0x82, p->model_FD8->pos60, 0);
        p->anim12C = 0x5D;
        p->stepE0++;
        return;
    case 1:
        if (0.0f >= p->timeD48) {
            p->timeD48 = 0.0f;
            p->anim12C = 0x5E;
            p->stepE0 = 2;
            sub_000CEE40(0, 0);
            if (p->fx60C)
                p->fx60C = m1_FxDrop0D00A0(p, p->fx60C);
            if (p->snd5F0 >= 0) {
                m1_SndStop048250(p->snd5F0);
                p->snd5F0 = -1;
            }
            a = p->model_FD8->anim30;
            m = sub_00083120(a, a->move08);
            sub_001AEDD0(p->model_FD8->anim30->clip14, m->len10);
            return;
        }
        p->timeD48 -= m1_frameTime42C858;
        if (sub_000CCCE0(p, 0)) {
            a = p->model_FD8->anim30;
            m = sub_00083120(a, a->move08);
            sub_001AEDD0(p->model_FD8->anim30->clip14, m->len10 * 4.0f);
            p->timeD48 -= m1_frameTime42C858 * two;
            return;
        }
        a = p->model_FD8->anim30;
        m = sub_00083120(a, a->move08);
        r = sub_001AEDD0(p->model_FD8->anim30->clip14, m->len10);
        return;
    case 2:
        if (!m1_ActReady0CF070(p))
            return;
        sub_000CA600(p);
        p->flags150 &= 0xFFFDDFFFu;
        p->anim12C = 0;
        if (m1_ActHp0CF1A0(p) > 0)
            r = abc_SetStateB(p, 7);
        else
            abc_SetStateB(p, 1);
        return;
    }
}
