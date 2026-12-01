/* Area m1, file 463: knock-back message reaction (0x0018EE50). Names inferred. */
#include <stdint.h>
#include <xmmintrin.h>
#include "m1_knock.h"

void rbj_VecNormalize(float *d, const float *s);
void rbj_VecScale(float *d, const float *s, float k);
void sub_001ADB60(float *d, const float *s, float k);     /* alias of rbj_VecScale */
void m1_FlatNorm094680(float *d, const float *s);
void r3_Spawn18E5A0(M1KnockObj *o);            /* regargs: o=ESI */
void r3_Spawn18E5F0(M1KnockObj *o);            /* regargs: o=EAX */
void rbj_SetState(M1KnockObj *o, M1KnockSelf *s, int st);

/* 0x0018EE50: react to message m unless a kind-1 knock is already running. Light hits
   (kinds 1-11 but 5, 32, 34) go to state 7 and may spawn the landing effect; kind 5
   pushes back 140 along the current push; kind 12 spawns 0x18E5A0 and goes to 7; kind
   14 stuns (state 6) unless grounded; kinds 26/28 push 70 away from the hitter (state
   4); kind 35 goes to 7; kind 42 pushes 60 along the message direction (state 5). The
   state is only set when it changes. Returns 1 when handled (0 for a grounded kind 14). */
int m1_KnockMsg18EE50(M1KnockObj *o, M1KnockSelf *s, M1KnockMsg *m)
{
    M1KnockState *k = s->knock74;
    volatile int ret;
    int light;
    int st;
    float *v;
    const float *volatile h;
    float scale;
    if (k->kind00 == 1 && k->busy04)
        return 0;
    ret = 1;
    light = 0;
    switch (m->kind00) {
    case 5:
        v = k->push0C;
        st = 5;
        rbj_VecNormalize(v, v);
        scale = -140.0f;
        goto push;
    case 14:
        if (s->flags20 & 1) {
            ret = 0;
            goto st7;
        }
        st = 6;
        break;
    case 26:
    case 28:
        h = o->hitter20->pos70;
        v = k->push0C;
        _mm_store_ss(&v[0], _mm_sub_ss(_mm_load_ss(&o->pos60[0]), _mm_load_ss(&h[0])));
        _mm_store_ss(&v[1], _mm_sub_ss(_mm_load_ss(&o->pos60[1]), _mm_load_ss(&h[1])));
        _mm_store_ss(&v[2], _mm_sub_ss(_mm_load_ss(&o->pos60[2]), _mm_load_ss(&h[2])));
        v[3] = o->pos60[3];
        st = 4;
        m1_FlatNorm094680(v, v);
        scale = 70.0f;
    push:
        rbj_VecScale(v, v, scale);
        k->spin1C[0] = 0.0f;
        k->spin1C[1] = 0.0f;
        k->spin1C[2] = 0.0f;
        k->spin1C[3] = 1.0f;
        break;
    case 42:
        st = 5;
        sub_001ADB60(k->push0C, m->dir20, 60.0f);
        k->spin1C[0] = 0.0f;
        k->spin1C[1] = 0.0f;
        k->spin1C[2] = 0.0f;
        k->spin1C[3] = 1.0f;
        break;
    case 12:
        st = 7;
        r3_Spawn18E5A0(o);
        break;
    case 1: case 2: case 3: case 6: case 7: case 8: case 9: case 10: case 11: case 32: case 34:
        light = 1;
    case 35:
    st7:
        st = 7;
        break;
    default:
        return 0;
    }
    if (st == s->state60)
        return 0;
    rbj_SetState(o, s, st);
    if (st == 7 && (s->flags20 & 1) && light)
        r3_Spawn18E5F0(o);
    return ret;
}
