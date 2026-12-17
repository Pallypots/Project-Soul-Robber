/* Area m1, file 746: enemy AI phase step with the shared stand-up exit (0x0014A360). Names inferred. */
#include <stdint.h>

typedef struct M1Ob746 {
    uint8_t unk000[0x0C]; uint32_t f0C; uint32_t f10; uint8_t unk014[0x30 - 0x14];
    void *anim30; uint8_t unk034[0x13C - 0x34]; int32_t snd13C;
} M1Ob746;
typedef struct M1St746 {
    uint32_t f00; uint8_t unk04[0x38 - 4]; int32_t n38; uint8_t unk3C[0x50 - 0x3C];
    uint32_t f50; uint8_t unk54[0x68 - 0x54]; float f68; float f6C;
} M1St746;
typedef struct M1Ai746 {
    uint8_t unk000[0x4C]; uint32_t f4C; uint8_t unk050[0x58 - 0x50]; int32_t n58; float f5C;
    uint8_t unk060[0x6C - 0x60]; int32_t snd6C; void *fx70; uint8_t unk074[0x278 - 0x74]; M1St746 *s278;
} M1Ai746;
extern float m1_frameTime42C858;
extern float m1_frameRate42C85C;
int  sub_00147270(int k, void *e);                          /* regargs: k=EAX e=EDI */
void sub_00147580(void *obj, int32_t st, void *act);        /* regargs: st=EBX act=ESI */
int  sub_00145780(void *o, float frame);
int  sub_001456E0(void *o, void *h, int a, int b);
void b4c_MotionSet156180(void *w, float a, float b, float c, float t);
void sub_00147710(void *e, int k, float a, float b, float c, int d);   /* regargs: e=ECX k=EAX */
int  sub_000833E0(void *a);
int  sub_00156040(void);                                    /* regargs: o=ESI */
int  sub_001C7EE1(void);                                    /* rand */
void m1_AiReset1134B0(void *e);
void m1_AiSway1561D0(M1St746 *s, float a, float b);
void sub_00113AA0(void *o, void *e);
void sub_00113190(void *o, void *e, int k);
void m1_SndStop048250(int h);
void m1_SndStop048250b(int h);                              /* same 0x048250; own name keeps the two exit heads apart */
void m1_ObjSnd05BE30(int h);
void sub_00033A70(void *p);
int  m1_AiGoto113040(void *o, void *e, int st);

/* same cleanup as m1_334's stand-up exit */
#define M1_EXIT746(k)                                        \
    M1_EXIT746_HEAD();                                       \
    M1_EXIT746_TAIL(k)

/* The first half: reset the AI, clear the flags, stop the voice. */
#define M1_EXIT746_HEAD()                                    \
    s = e->s278;                                             \
    m1_AiReset1134B0(e);                                     \
    o->f0C |= 0xE0;                                          \
    o->f10 &= 0xFFFFFEC8u;                                   \
    e->f4C &= ~0x100u;                                       \
    s->f00 &= ~0x17u;                                        \
    s->f50 &= 0xFFDBEEBFu;                                   \
    m1_AiSway1561D0(s, -10.0f, m1_frameRate42C85C * 10.0f);  \
    if (s->f50 & 0x10000) {                                  \
        sub_00113AA0(o, e);                                  \
        e->f4C |= 0x200;                                     \
        s->f50 &= ~0x10000u;                                 \
    }                                                        \
    if (s->f50 & 0x100000) {                                 \
        s->f50 &= ~0x100000u;                                \
        sub_00113190(o, e, 1);                               \
    }                                                        \
    if (e->snd6C != -1) {                                    \
        m1_SndStop048250(e->snd6C);                          \
        e->snd6C = -1;                                       \
    }

/* The second half of the exit (the original shares it between two copies). */
#define M1_EXIT746_TAIL(k)                                   \
    m1_ObjSnd05BE30(o->snd13C);                              \
    if (e->fx70) {                                           \
        sub_00033A70(e->fx70);                               \
        e->fx70 = 0;                                         \
    }                                                        \
    m1_AiGoto113040(o, e, k)

/* 0x14A360: phase step. Any of conditions 0..2 hands over to 0x147580 (k 0xC).
   Steps 0/2 wait for frame 22 (2 jumps to 10); 1 and 10 enter state 0x21, 10 also
   starts the motion and node 4; 11 waits for the animation, then leaves through the
   stand-up exit: trigger -> 0xC, flag 0x400 -> 0x147580 (k 0x10), idle -> 8 or 5
   by the lean value, else 1 in 8 times nudges the lean by 180 (clamped 0..200) -> 1, or 5. */
void m1_AiPhase14A360(M1Ob746 *o, M1Ai746 *e)
{
    M1St746 *t = e->s278, *s, *p;
    float v;

    {
        volatile int r;
        r = sub_00147270(0, e) || sub_00147270(1, e) || sub_00147270(2, e);
        if (r) {
            sub_00147580(o, 0xC, e);
            return;
        }
    }
    switch (e->n58) {
    case 0:
        if (sub_00145780(o, 22.0f))
            e->n58++;
        return;
    case 1:
        sub_001456E0(o, e, 0x21, 0);
        e->n58++;
        return;
    case 2:
        if (sub_00145780(o, 22.0f))
            e->n58 = 10;
        return;
    case 10:
        sub_001456E0(o, e, 0x21, 0);
        b4c_MotionSet156180(t, m1_frameRate42C85C * -5.0f, 0.0f, 0.0f, m1_frameTime42C858 * 0.003f);
        e->f5C = 0.0f;
        sub_00147710(e, 4, 25.0f, 1.0f, 1.0f, 0);
        e->n58++;
        return;
    case 11:
        if (!sub_000833E0(o->anim30))
            return;
        if (sub_00156040()) {
            M1_EXIT746(0xC);
            return;
        }
        if (t->f50 & 0x400) {
            sub_00147580(o, 0x10, e);
            return;
        }
        if (t->n38 == 0) {
            if (t->f68 >= 170.0f) {
                M1_EXIT746(8);
            } else {
#define m1_SndStop048250 m1_SndStop048250b
                M1_EXIT746_HEAD();
#undef m1_SndStop048250
                goto tail5;
            }
            return;
        }
        if (sub_001C7EE1() & 7) {
            M1_EXIT746_HEAD();
        tail5:
            M1_EXIT746_TAIL(5);
            return;
        }
        p = e->s278;
        v = p->f6C + 180.0f;
        p->f6C = v;
        if (0.0f > v)
            p->f6C = 0.0f;
        else if (v > 200.0f)
            p->f6C = 200.0f;
        M1_EXIT746(1);
        return;
    }
}
