/* Area m1, file 404: scripted grab sequence step. Names inferred. */
#include "m1_enemy.h"
#include "m1_script.h"
#include "m1_aim.h"
#include <xmmintrin.h>

extern float m1_frameTime42C858;
extern float m1_frameRate42C85C;
void  b10_ScrApply(int k);                                  /* 0x00101240 */
void  b10_ScrSend(int k);                                   /* 0x00101280 */
/* 0x1023A0 takes k in ecx and t in xmm1; written as ordinary parameters. */
void  sub_001023A0(int k, float t);
void  a1b_SetPair(int frames, float k);                     /* 0x00019350 */
int   acb_PlayerState45(void);                              /* 0x000F6A80 */
uint8_t *r1b_PartItemChecked(M1Actor *o, int part);         /* 0x0001D0F0 */
void  sub_000F5D40(void *d, const void *s);                 /* 16-byte copy */
int   m1_LockOn0F61D0(M1Actor *o, M1Sphere *s, int mask, float *hit);   /* -1 = no hit */
int   afc_NodeActive(M1Actor *o);
void  afc_SetLaunch(M1Actor *o, float a, float b, float c, const void *tbl);
void  sub_001AD940(float *m);                               /* identity */
void  sub_001AD8E0(float *d, const float *s, float a);      /* d = s rotated about Y by a */
void  m1_VecXform1AD9B0(float *d, const float *m, const float *v);
extern const uint8_t m1_launchTbl278F64[];

/* 0x103880: script phase 0 of a grab: under 1.05 s held clear the timer, else run 0x1023A0
   (0, 2.55); once past 2.92 s set the 90 / frame-time pair (1.4) and reset the timer to 2.55;
   between 2.58 s and 3.03 s probe a 27.5 sphere 5 above part 0x1A for mask 3 (once a hit
   lands, remember it); when the node is active, send 0x22, launch (1, -84, 43), turn the
   launch vector by the yaw and go to phase 1. Phase 1 waits for the limit, then applies 9. */
void m1_GrabStep103880(M1Actor *o, M1EnemyAi *e)
{
    M1Script *s = m1_scr3F6130;
    float hit[4];
    M1Sphere sp;
    float m[16];
    switch (s->phase) {
    case 0:
        break;
    case 1:
        if (s->timer >= s->limit) {
            b10_ScrApply(9);
            return;
        }
        s->timer += m1_frameRate42C85C;
        return;
    default:
        return;
    }
    if (1.05f > e->holdTime)
        s->timer = 0.0f;
    else
        sub_001023A0(0, 2.55f);
    if (!s->paired && e->holdTime > 2.91666f) {
        a1b_SetPair(_mm_cvtt_ss2si(_mm_set_ss(90.0f / m1_frameTime42C858)), 1.4f);   /* SSE truncation as in the original */
        s->paired = 1;
        s->timer = 2.55f;
    }
    if (!acb_PlayerState45() && !s->probed && e->holdTime > 2.5833f && 3.03f > e->holdTime) {
        sub_000F5D40(sp.c, r1b_PartItemChecked(o, 0x1A) + 0x70);
        sp.c[1] += 5.0f;
        sp.r = 27.5f;
        if (m1_LockOn0F61D0(o, &sp, 3, hit) != -1)
            s->probed = 1;
    }
    if (afc_NodeActive(o)) {
        b10_ScrSend(0x22);
        afc_SetLaunch(o, 1.0f, -84.0f, 43.0f, m1_launchTbl278F64);
        sub_001AD940(m);
        sub_001AD8E0(m, m, o->yaw);
        m1_VecXform1AD9B0(o->launch, m, o->launch);
        s->phase++;
        s->timer = 0.0f;
    }
}
