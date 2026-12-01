/* Area m1, file 457: spinning enemy clip events (0x000F13B0). Names inferred. */
#include <stdint.h>
#include <xmmintrin.h>
#include "m1_spinner.h"

extern void   *m1_scene42C8E4;                   /* 0x0042C8E4 */
extern float   m1_frameRate42C85C;               /* 0x0042C85C */
extern uint8_t m1_spinYaw318BF0[];               /* 0x00318BF0 */
void   r4_NodeDetach(void *n);
void   r1i_UnitsAttach(void *scene, M1SpinObj *o, int layer, int a, int b);
__m128 sub_0010A140(const void *tbl);            /* regargs: tbl=EAX; float result in XMM0 */
void   r2_CheckStateE3380(M1SpinObj *o, int v);  /* regargs: o=EAX */
float *sub_0001D0F0(M1SpinObj *o, int joint);
void   rbj_MatIdentity(float *m);
void   rbj_MatRotY(float *d, const float *s, float a);
void   sub_000F5D40(float *dst, const float *src);
int    r4d_PartsMask(M1SpinClip *c, int v);
void  *sub_0001D960(M1SpinObj *o, int kind);
void   sub_000F3D10(M1SpinObj *o, void *c, int v);

/* 0x000F13B0: by clip progress (frame over length): past 93 the body drops to (0, -12.5, 0);
   past 50 it detaches once, reattaches to the scene, turns by the table yaw and resets its
   spin; between 50 and 92 the spin turns at -4.49 rad/s (wrapped to [-pi, pi]) and joint 1
   takes the spin matrix. When the clip's parts finish the state ends. */
void m1_SpinEvents0F13B0(M1SpinObj *o, M1SpinState *h)
{
    float m[16];
    float r;
    float x;
    float *j;
    M1SpinClip *c = o->anim30->clip14;
    r = c->frameD8 / c->lengthC4;
    if (r > 93.0f) {
        o->pos60[0] = 0.0f;
        o->pos60[1] = 0.0f;
        o->pos60[2] = 0.0f;
        o->pos60[3] = 1.0f;
        o->pos60[1] = -12.5f;
    } else if (r > 50.0f && h->attached8C) {
        h->attached8C = 0;
        r4_NodeDetach(o->node20);
        r1i_UnitsAttach(m1_scene42C8E4, o, o->layer14C, 5, 0x11);
        o->yaw54 = _mm_cvtss_f32(sub_0010A140(m1_spinYaw318BF0)) + o->yaw54;
        h->spinA4 = 0.0f;
        r2_CheckStateE3380(o, 0);
    }
    c = o->anim30->clip14;
    r = c->frameD8 / c->lengthC4;
    if (r >= 50.0f && 92.0f > r) {
        _mm_store_ss(&h->spinA4, _mm_add_ss(_mm_mul_ss(_mm_load_ss(&m1_frameRate42C85C), _mm_set_ss(-4.48798990f)), _mm_load_ss(&h->spinA4)));
        if (h->spinA4 > 3.14159274f) {
            x = h->spinA4;
            do {
                x -= 6.28318548f;
            } while (x > 3.14159274f);
            h->spinA4 = x;
        }
        if (-3.14159274f > h->spinA4) {
            x = h->spinA4;
            do {
                x += 6.28318548f;
            } while (-3.14159274f > x);
            h->spinA4 = x;
        }
        j = sub_0001D0F0(o, 1);
        rbj_MatIdentity(m);
        rbj_MatRotY(m, m, h->spinA4);
        sub_000F5D40(j, m);
        sub_000F5D40(j + 4, m + 4);
        sub_000F5D40(j + 8, m + 8);
    }
    if (r4d_PartsMask(o->anim30->clip14, 0) & 2)
        sub_000F3D10(o, sub_0001D960(o, 5), 0);
}
