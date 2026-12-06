/* Area m1, file 547: scatter/pulse step 0x0010E8B0. Names inferred. */
#include "oogie.h"
#include "shared_decls.h"
#include "m1_scatter.h"

float m1_Fmodf1A3F00(float x, float y);
float m1_Sinf1A3ED0(float x);
extern float m1_pulseRate31A128, m1_pulseAmp31A124;
void  m1_SndStop048250(int h);
void  sub_000F3B30(M1ScatObj *o, int k);
void  sub_000F3D10(M1ScatObj *o, void *c, int st);
int   aab_Rand(void);
void  sub_00034DD0(void *h, float *a, float *b, float *c);
void  sub_000F3DA0(M1ScatObj *o, int a, int b, int c);
void  sub_0010D2B0(M1ScatObj *o, int id);   /* regarg o=EAX */

/* 0x0010E8B0: animation 0x10: up to 10 times, each time the timer reaches the next mark, start a
   random motion (7 or 0) at a random point within 30 of o (height -80), then set the next mark 0.2
   later; when the animation reports flag 2 go to animation 0x11, start component 5 (0x1BF), attach
   handle 6 and reset the timer. Animation 0x11: pulse the glow (sin of the timer over a 2/rate
   period, x amp + 128); after 2 time units free the handle, stop component 5's sound, clear
   component 5 and switch it to state 0x12. */
void m1_ScatterStep10E8B0(M1ScatObj *o, M1ScatWork *w)
{
    float vb[4], va[4], vc[4], m[16];
    void *c;
    volatile int k;

    switch (o->anim30->kind08) {
    case 0x11:
        w->nodeC8->part20->meshC4->fE8 =
            m1_Sinf1A3ED0(m1_Fmodf1A3F00(w->t68, 2.0f / m1_pulseRate31A128) * 6.2831855f
                          / (2.0f / m1_pulseRate31A128)) * m1_pulseAmp31A124 + 128.0f;
        if (!(w->t68 >= 2.0f))
            return;
        if (w->hE0) {
            sub_00033A70(w->hE0);
            w->hE0 = 0;
        }
        c = sub_0001D960(o, 5);
        if (((M1ScatWork *)c)->sndE4 >= 0) {
            m1_SndStop048250(((M1ScatWork *)c)->sndE4);
            ((M1ScatWork *)c)->sndE4 = -1;
        }
        sub_000F3B30(o, 5);
        sub_000F3D10(o, sub_0001D960(o, 5), 0x12);
        return;
    case 0x10:
        if (w->count188 < 10 && w->t68 >= w->next18C) {
            va[0] = 0.0f;
            va[2] = 0.0f;
            va[3] = 1.0f;
            va[1] = -1.0f;
            vb[0] = 0.0f;
            vb[1] = 0.0f;
            vb[2] = 0.0f;
            vb[3] = 1.0f;
            vb[2] = (float)aab_Rand() * 3.051851e-05f * 30.0f;
            sub_001AD940(m);
            sub_001AD8E0(m, m, (float)(aab_Rand() % 360) * 3.1415927f * 0.0055555557f);
            sub_001AD9B0(vb, m, vb);
            vb[0] += o->f60;
            vb[1] = -80.0f;
            vb[2] += o->f68;
            vc[0] = 0.0f;
            vc[1] = 0.0f;
            vc[2] = 0.0f;
            vc[3] = 1.0f;
            k = aab_Rand() % 2;
            sub_00034DD0(sub_00035D80(o, k ? 0 : 7, 1), vb, vc, va);
            w->count188++;
            w->next18C = w->t68 + 0.2f;
        }
        if (sub_001AEE90(o->anim30->p14, 0) & 2) {
            sub_000F3DA0(o, 0x11, 0, 0);
            sub_0010D2B0(o, 0x1BF);
            w->hE0 = sub_00036750(o, 6);
            w->t68 = 0.0f;
        }
        return;
    }
}
