/* Area m1, file 676: chase-the-target step (0xFB750). Names inferred. */
#include <stdint.h>

typedef struct M1Tg676 { uint8_t unk00[0x60]; float pos60[4]; } M1Tg676;
typedef struct M1St676 {
    uint8_t  unk00[0xBC];
    uint16_t doneBC;        /* +0xBC */
    uint8_t  unkBE[2];
    float    reachC0;       /* +0xC0 */
} M1St676;
typedef struct M1Ev676 { uint8_t unk00[0x68]; float time68; int32_t kind6C; } M1Ev676;
extern M1Tg676 *g_playerObj;
M1St676 *sub_000F5F80(void *o);                       /* behaviour state of o */
M1Tg676 *r2_NearTarget(M1St676 *st);                  /* 0x000FB6C0 regargs: st=EDI */
float    r2c_DistTo(M1Tg676 *o, M1Tg676 *t, float step);   /* 0x000F7C40 */
float    r2c_BossStepSpeed(M1Tg676 *o);               /* 0x000F7AE0 */
void     rfl_ActorStep(M1Tg676 *o);                   /* 0x000F7C70 */
void     sub_000F62C0(M1St676 *st, int k);
float    sub_001B2770(const float *a, const float *b);   /* distance */
extern float m1_frameTime42C858;

/* 0xFB750: kind 7 chases the player, kind 8 the nearest target (hangs when there is
   none), any other kind just switches the state to 0 and ends. o turns toward the
   target by 4 degrees per frame and moves; a non-player target within 10 switches the
   state to 0x11, the player within the state's reach ends the step at once; otherwise
   the step ends after 4 (kind 7) or 5.5 (kind 8) units of time. The x87 results of the
   turn and speed calls are dropped; the time limit is left unset for any other kind as
   in the original. Stack args (o e). */
void m1_Chase0FB750(M1Tg676 *o, M1Ev676 *e)
{
    M1St676 *st;
    M1Tg676 *t;
    float lim;

    st = sub_000F5F80(o);
    if (e->kind6C == 7) {
        t = g_playerObj;
        goto go;
    } else if (e->kind6C == 8) {
        t = r2_NearTarget(st);
        if (t != 0)
            goto go;
        for (;;);
    } else {
        sub_000F62C0(st, 0);
        st->doneBC = 1;
        return;
    }
go:
    r2c_DistTo(o, t, m1_frameTime42C858 * 0.0698131695f);
    r2c_BossStepSpeed(o);
    rfl_ActorStep(o);
    if (t != g_playerObj) {
        if (10.0f > sub_001B2770(o->pos60, t->pos60))
            sub_000F62C0(st, 0x11);
    } else if (st->reachC0 > sub_001B2770(o->pos60, g_playerObj->pos60)) {
        st->doneBC = 1;
        return;
    }
    if (e->kind6C == 7)
        lim = 4.0f;
    else if (e->kind6C == 8)
        lim = 5.5f;
    if (e->time68 > lim)
        st->doneBC = 1;
}
