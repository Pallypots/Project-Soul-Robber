/* Area m1, file 445: two-target shot attack (0x00185E10). Names inferred. */
#include <stdint.h>
#include "m1_probe.h"

extern uint8_t g_stats[];                                 /* 0x0041FEC0 */
extern M1ProbeTarget *g_playerObj;                        /* 0x00420E98 */
int   sub_000CF4F0(void *stats);                          /* player state */
int   sub_00113870(M1ProbeTarget *o, M1Probe *p, M1ProbeTarget *tgt, int i, float *out);
void  rbj_VecSub(float *out, const float *a, const float *b);
void  rbj_VecNormalize(float *d, const float *s);
int   sub_000D3BF0(void *stats, M1ProbeTarget *o, int n, float *out, float *dir);
void  m1_FireOwnedC6CD0(M1ProbeTarget *t);
void  sub_00113370(M1Probe *h, M1ProbeCmd *c);

/* 0x00185E10: try command c's shot against the player (unless the player is in states
   4, 5, 6 or 8) and against h's locked kind-13 target. A player hit flags h (and the rig
   on a block result 2) and clears the player try; a target hit fires it, flags the rig and
   clears the target try. When both tries are spent the command ends (0x113370). */
void m1_ShotPair185E10(M1ProbeTarget *o, M1Probe *h, M1ProbeCmd *c)
{
    float d[4];
    float out[4];
    M1ProbeRig *r = h->rig278;
    M1ProbeTarget *t;
    int i;
    int k;
    for (i = 0; i < 2; i++) {
        if (i == 0) {
            if (!(int)c->tryPlayer18)
                continue;
            k = sub_000CF4F0(g_stats);
            if (k == 4 || k == 5 || k == 6 || k == 8)
                continue;
            t = g_playerObj;
        } else {
            if (i == 1 && !(int)c->tryLock1C)
                continue;
            if (h->active0F8 != 1)
                continue;
            t = h->target104;
            if (!(t->flags0C & 1))
                continue;
            if (t->kind04 != 0xd)
                continue;
        }
        if (!t)
            continue;
        if (sub_00113870(o, h, t, (int)c->shot10, out) < 0)
            continue;
        if (i == 0) {
            rbj_VecSub(d, g_playerObj->pos60, o->pos60);
            d[1] = 0.0f;
            d[3] = 1.0f;
            rbj_VecNormalize(d, d);
            k = sub_000D3BF0(g_stats, o, (int)c->shot10, out, d);
            if (k == 1) {
                h->flags04C |= 0x100;
                c->tryPlayer18 = 0.0f;
            } else {
                if (k == 2) {
                    h->flags04C |= 0x100;
                    r->flags18 |= 0x400;
                }
                c->tryPlayer18 = 0.0f;
            }
        } else {
            m1_FireOwnedC6CD0(t);
            r->flags18 |= 0x10000;
            c->tryLock1C = 0.0f;
        }
    }
    if (!(int)c->tryPlayer18 && !(int)c->tryLock1C)
        sub_00113370(h, c);
}
