/* Area m1, file 440: shot probe and hit effect (0x00167A90). Names inferred. */
#include <stdint.h>
#include "m1_probe.h"

extern uint8_t g_stats[];                                 /* 0x0041FEC0 */
extern M1ProbeTarget *g_playerObj;                        /* 0x00420E98 */
void  sub_000F5D40(float *dst, const float *src);
int   sub_00113870(M1ProbeTarget *o, M1Probe *p, M1ProbeTarget *tgt, int i, float *out);
void  rbj_VecSub(float *out, const float *a, const float *b);
void  m1_FireOwnedC6CD0(M1ProbeTarget *t);
int   sub_000D3BF0(void *stats, M1ProbeTarget *o, int n, float *out, float *dir);
void *sub_00035D80(M1ProbeTarget *o, int kind, int a);
void  sub_00034E00(void *fx, const float *pos, const float *dir, const float *col);

/* 0x00167A90: probe owner e's first shot from o toward its locked target (or the player).
   On a hit, a locked target fires and the effect points straight up at the target; else the
   player is tested directly and the effect points along the hit direction. Either way a
   green effect plays at the hit point and the state is marked as fired; a state still
   flagged busy hangs. regargs: o=EDI. */
void m1_ShotProbe167A90(M1ProbeTarget *o, M1ProbeOwner *e)
{
    float dir[4];
    float at[4];
    float col[4];
    float lockPos[4];
    M1Probe p;
    M1ProbeState *s;
    M1ProbeTarget *t;
    int r;
    int kind;
    if (!o || !e || !e->shots30)
        return;
    s = e->state74;
    if ((s->flags0 & 0x4000000) && (t = s->lock40) != 0)
        sub_000F5D40(lockPos, t->pos60);
    else
        t = g_playerObj;
    p.shots30 = e->shots30;
    p.active0F8 = 1;
    p.target104 = t;
    r = sub_00113870(o, &p, t, 0, at);
    rbj_VecSub(dir, t->pos60, o->pos60);
    dir[3] = 1.0f;
    if (r < 0)
        return;
    if (s->flags0 & 0x4000000) {
        m1_FireOwnedC6CD0(s->lock40);
        kind = 5;
        sub_000F5D40(at, lockPos);
        dir[2] = 0.0f;
        dir[0] = 0.0f;
        dir[3] = 1.0f;
        dir[1] = 1.0f;
        at[1] = o->pos60[1];
    } else {
        int ok = sub_000D3BF0(g_stats, o, 0, at, dir) != -1;
        kind = 0;
        if (!ok)
            return;
    }
    col[0] = 0.0f;
    col[1] = 1.0f;
    col[2] = 0.0f;
    col[3] = 1.0f;
    sub_00034E00(sub_00035D80(o, kind, 3), at, dir, col);
    s->flags0 = (s->flags0 & ~0x20000) | 0x2000;
    if (s->flags0 & 0x4000)
        for (;;)
            ;
}
