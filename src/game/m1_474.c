/* Area m1, file 474: orb burst effect step (0x1991F0). Names inferred. */
#include "m1_enemy.h"
#include "m1_ent.h"
#include "m1_fxctl.h"

extern uint8_t g_stats[];
extern M1Actor *g_playerObj;
extern float m1_orbF32C8C8, m1_orbF32C8D0, m1_orbF32C8F0, r4c_g32C8DC;
M1Joint *m1_JointB1D0F0(M1Actor *o, int k);
void  sub_000F5D40(float *d, const float *s);
void  m1_TgtInfo0C4250(void *p, M1Volume *box, float *ab);
void  sub_001AD9F0(float *d, const float *a, const float *b);
int   rbk_JackHit0D3BF0(void *p, M1Actor *o, int kind, float *point, float *dir);
void  sub_00033A70(void *chain);
int   aab_Rand(void);
void  sub_00189DA0b(void *o, M1FxCtl *a, int step);   /* 0x189DA0 alias keeps the two step changes apart */
void  m1_SpawnKindED630(int a, int b, float *pos, float *rot, int c);
void  aab_Effect494D0(int id, float *pos, int c);
void  r4c_CamPointM(float *out, M1Actor *o);      /* 0x198DA0 regargs: out=ESI o=EDI */
void *aab_Attach36750(M1Actor *o, int k);
void  sub_00034CF0(void *h, float a, float b, float c, float d);

/* 0x1991F0: orb effect step: if the orb is in the player's view box and hits Jack, free its
   chain and go to step 4. After the start delay, once: spawn a burst (kind 5/0x16) at its
   floor point with a random spin, play sound 0x1DE and attach a chain at its camera point.
   Near the start, drain the joint's value; when the timer runs out go to step 3. */
void m1_OrbBurst1991F0(M1Actor *o, M1FxCtl *a) {
    M1OrbWork *w = (M1OrbWork *)a->work;
    M1Joint *j;
    M1Volume me, view;
    float hit[4], d[4], rot[4], keep[4], cam[4];
    void *h;
    j = m1_JointB1D0F0(o, 2);
    sub_000F5D40(me.pos, o->pos);
    me.pos[3] = m1_orbF32C8D0;
    m1_TgtInfo0C4250(g_stats, &view, d);
    view.radius = d[0];
    view.height = d[1];
    if (sub_000EE2B0(&me, &view, hit) == 1) {
        sub_001AD9F0(d, g_playerObj->pos, o->pos);
        d[3] = 1.0f;
        if (rbk_JackHit0D3BF0(g_stats, o, 0, hit, d) == 1) {
            if (w->chain) {
                sub_00033A70(w->chain);
                w->chain = 0;
            }
            sub_00189DA0b(o, a, 4);
            ((M1OrbWork *)a->work)->flags = 0;
            return;
        }
    }
    if (a->time >= m1_orbF32C8F0 && !(w->flags & 1)) {
        rot[0] = 0.0f;
        rot[1] = 0.0f;
        rot[2] = 0.0f;
        rot[3] = 1.0f;
        rot[2] = (float)(aab_Rand() % 360) * 3.14159274f * 0.0055555557f;
        sub_000F5D40(keep, o->pos);
        o->pos[1] = 0.0f;
        m1_SpawnKindED630(5, 0x16, o->pos, rot, 0);
        sub_000F5D40(o->pos, keep);
        if (w->chain) {
            sub_00033A70(w->chain);
            w->chain = 0;
        }
        aab_Effect494D0(0x1DE, o->pos, 0);
        r4c_CamPointM(cam, o);
        h = aab_Attach36750(o, 2);
        w->chain = h;
        sub_00034CF0(h, cam[0], cam[1], cam[2], cam[3]);
        w->flags |= 1;
    }
    if (r4c_g32C8DC >= a->time)
        j->f38 -= w->drain / m1_orbF32C8C8;
    if (0.0f >= a->timer) {
        sub_00189DA0(o, a, 3);
        ((M1OrbWork *)a->work)->flags = 0;
    }
}
