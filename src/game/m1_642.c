/* Area m1, file 642: boss hit message (0x0017F0F0). Names inferred. */
#include <stdint.h>

typedef struct M1Boss642 { uint8_t unk000[0x130]; void *motions130; } M1Boss642;
typedef struct M1BossW642 {
    uint8_t  unk00[8];
    int32_t  link08;        /* +0x08 */
    uint8_t  unk0C[0x10];
    float    t1C;           /* +0x1C */
    float    t20;           /* +0x20 */
    uint8_t  unk24[0x10];
    float    sx34, sy38;    /* +0x34, +0x38 */
    float    s3C;           /* +0x3C */
} M1BossW642;
typedef struct M1BossCtl642 { uint8_t unk000[0x274]; float hp274; M1BossW642 *w278; } M1BossCtl642;
typedef struct M1Msg642 { int32_t kind00; uint8_t unk04[8]; float dmg0C; float pos10[4]; } M1Msg642;
extern int32_t m1_stage3FE064;          /* 0x003FE064 */
extern float   rbl_hp3FE09C[3];         /* 0x003FE09C */
void  sub_000C75E0(M1Boss642 *o);
int   sub_00036750(M1Boss642 *o, int v);
void *r1c_ListPlayMotion(void *o, void *l, int id, int flags);
void  sub_00033880(void *h, float *out);
void  sub_00034E00(void *o, void *a, void *s1, void *s2);

/* 0x0017F0F0: hit message m for boss o (control ctl): kinds 1-3, 5, 10 and
   29 hit; 32 hits after 0x000C75E0; 34 hits once (links o, 0.4 timer); 35
   hits unless its cooldown runs (1.3). A hit sets the flash scale, plays
   motion 0 at the hit point and takes 0.3 of the damage off the stage's
   boss health (not below 0), which ctl shows. Returns 1 for a hit. */
int m1_BossHit17F0F0(M1Boss642 *o, M1BossCtl642 *ctl, M1Msg642 *m)
{
    M1BossW642 *w = ctl->w278;
    void *h;
    float scl[4], mtx[8], at[4];
    int i;

    switch (m->kind00) {
    case 1: case 2: case 3: case 5: case 10: case 29:
        break;
    case 32:
        sub_000C75E0(o);
        break;
    case 34:
        w->t1C = 0.4f;
        if (w->link08 != 0)
            return 0;
        w->link08 = sub_00036750(o, 1);
        break;
    case 35:
        if (w->t20 > 0.0f)
            return 0;
        w->t20 = 1.3f;
        break;
    default:
        return 0;
    }
    scl[0] = 0.0f;
    scl[1] = 1.0f;
    scl[2] = 0.0f;
    scl[3] = 1.0f;
    w->s3C = 0.5f;
    w->sx34 = 1.4f;
    w->sy38 = 1.4f;
    h = r1c_ListPlayMotion(o, o->motions130, 0, 3);
    sub_00033880(h, mtx);
    sub_00034E00(h, m->pos10, at, scl);
    i = m1_stage3FE064;
    rbl_hp3FE09C[i] -= m->dmg0C * 0.3f;
    if (0.0f > rbl_hp3FE09C[i])
        rbl_hp3FE09C[i] = 0.0f;
    ctl->hp274 = rbl_hp3FE09C[i];
    return 1;
}
