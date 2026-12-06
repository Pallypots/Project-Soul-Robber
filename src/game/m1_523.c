/* Area m1, file 523: player bow sequence. Names inferred. */
#include <stdint.h>

typedef struct M1Skel523 { uint8_t unk00[0xC4]; uint8_t *mtxC4; } M1Skel523;   /* bone matrices; head at +0xC00 */
typedef struct M1Bone523 { uint8_t unk00[0x20]; M1Skel523 *skel20; } M1Bone523;

typedef struct M1Player523 {
    uint8_t  unk000[0xE0];
    uint32_t stepE0;                  /* +0x0E0 */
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
    uint8_t  unk154[0x1B8 - 0x154];
    int32_t  local1B8;                /* +0x1B8 */
    uint8_t  unk1BC[0xFD8 - 0x1BC];
    void    *model_FD8;               /* +0xFD8 */
} M1Player523;

void  sub_000CEE40(int a, int b);
M1Bone523 *m1_ObjBone01D290(void *model, int id);
void  sub_000F5D40(float *d, const float *s);
void  r4e_MatIdentity(void *m);
void  sub_001AD8B0(void *d, const void *s, float a);
void  sub_001AD8E0(void *d, const void *s, float a);
void  sub_001AD910(void *d, const void *s, float a);
void  r2d_TintA(void);
void  r2d_TintB(void);
int   m1_ActReady0CF070(M1Player523 *p);

/* 0x000BF3D0: bow sequence step: stop, then by step 0 start (anim 0x7F, flag 0x28000000, step 1; local player tilts
   the head 25 degrees and tints), 8 (anim 0x7A, step 9, tint B), 9/10/12 advance after 68/129/60 timer units, 11
   advances once the action is ready (anim 0x7B). Steps 9..11 of the local player tilt the head by 25 - timer
   degrees, no less than -31. */
void m1_PlayerBowBF3D0(M1Player523 *p)
{
    float v[4];
    M1Skel523 *s;
    float a;
    p->vel110[2] = 0.0f;
    p->vel110[1] = 0.0f;
    p->vel110[0] = 0.0f;
    p->f148 = 0.0f;
    switch (p->stepE0) {
    case 0:
        p->vel110[2] = 0.0f;
        p->vel110[1] = 0.0f;
        p->vel110[0] = 0.0f;
        p->anim12C = 0x7F;
        p->f11C = 1.0f;
        p->flags150 |= 0x28000000;
        p->stepE0 = 1;
        sub_000CEE40(1, 1);
        if (p->local1B8 != 1)
            return;
        s = m1_ObjBone01D290(p->model_FD8, 0)->skel20;
        v[0] = 0.0f;
        v[1] = 0.0f;
        v[2] = 0.0f;
        v[3] = 0.0f;
        sub_000F5D40(v, (float *)(s->mtxC4 + 0xC30));
        r4e_MatIdentity(s->mtxC4 + 0xC00);
        sub_001AD8B0(s->mtxC4 + 0xC00, s->mtxC4 + 0xC00, 0.436332315f);
        sub_001AD8E0(s->mtxC4 + 0xC00, s->mtxC4 + 0xC00, 0.0f);
        sub_001AD910(s->mtxC4 + 0xC00, s->mtxC4 + 0xC00, 0.0f);
        sub_000F5D40((float *)(s->mtxC4 + 0xC30), v);
        r2d_TintA();
        break;
    case 8:
        p->anim12C = 0x7A;
        p->timerE8 = 0.0f;
        p->stepE0 = 9;
        sub_000CEE40(0, 0);
        if (p->local1B8 != 1)
            return;
        r2d_TintB();
        break;
    case 9:
        if (p->timerE8 > 68.0f) {
            sub_000CEE40(1, 1);
            p->stepE0++;
        }
        break;
    case 10:
        if (p->timerE8 > 129.0f) {
            sub_000CEE40(0, 0);
            p->stepE0++;
        }
        break;
    case 11:
        if (m1_ActReady0CF070(p)) {
            sub_000CEE40(1, 1);
            p->anim12C = 0x7B;
            p->timerE8 = 0.0f;
            p->stepE0++;
        }
        break;
    case 12:
        if (p->timerE8 > 60.0f) {
            sub_000CEE40(0, 0);
            p->stepE0++;
        }
        break;
    }
    if (p->local1B8 != 1 || p->stepE0 <= 8 || ((volatile M1Player523 *)p)->stepE0 > 11)
        return;
    s = m1_ObjBone01D290(p->model_FD8, 0)->skel20;
    v[0] = 0.0f;
    v[1] = 0.0f;
    v[2] = 0.0f;
    v[3] = 0.0f;
    a = 25.0f - p->timerE8;
    if (-31.0f > a)
        a = -31.0f;
    sub_000F5D40(v, (float *)(s->mtxC4 + 0xC30));
    r4e_MatIdentity(s->mtxC4 + 0xC00);
    sub_001AD8B0(s->mtxC4 + 0xC00, s->mtxC4 + 0xC00, a * 3.14159274f * 0.00555555569f);
    sub_001AD8E0(s->mtxC4 + 0xC00, s->mtxC4 + 0xC00, 0.0f);
    sub_001AD910(s->mtxC4 + 0xC00, s->mtxC4 + 0xC00, 0.0f);
    sub_000F5D40((float *)(s->mtxC4 + 0xC30), v);
}
