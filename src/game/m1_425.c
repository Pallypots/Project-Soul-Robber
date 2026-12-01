/* Area m1, file 425: motion block phase step. Names inferred. */
#include <stdint.h>
#include <xmmintrin.h>
#include "m1_enemy.h"
#include "m1_motblk.h"

extern float m1_frameTime42C858;
extern float m1_fx378188[], m1_fx378198[];
void  sub_000C77B0(M1MotBlock *m);           /* regargs: m=EAX */
void  sub_000C9280(M1MotBlock *m);           /* regargs: m=EAX */
void  m1_MotReset0C7340(M1MotBlock *m);      /* regargs: m=ESI */
void *sub_00035D80(M1Actor *o, int motion, int k);
void  sub_000F5D40(float *d, const float *s);
void  sub_00034E00(void *h, const float *pos, const float *a, const float *b);
void  m1_FxScale034DA0(void *h, float s);

/* 0x000C9840: by phase: 0 counts the timer down and marks the block finished at 0; 8 starts
   (resets the timer, and when the node has a model plays player motion 0x45 and places its
   effect 12 below the block position at scale 2), plays sound 0x49 there and moves to 9;
   9 runs the block, counts up and resets after 300 frames. m arrives in EAX; the callees'
   register inputs are written as ordinary parameters. */
void m1_MotStep0C9840(M1MotBlock *m)
{
    float v[4];
    void *h;
    switch (m->phase10) {
    case 0:
        {
            __m128 t = _mm_sub_ss(_mm_load_ss(&m->t4), _mm_load_ss(&m1_frameTime42C858));
            _mm_store_ss(&m->t4, t);
            if (_mm_comige_ss(_mm_setzero_ps(), t))
                m->flags0 |= 0x40000000;
        }
        break;
    case 8:
        sub_000C77B0(m);
        m->t4 = 0.0f;
        v[0] = 0.0f;
        v[1] = 0.0f;
        v[2] = 0.0f;
        v[3] = 1.0f;
        if (m->ndE8 != 0 && m->ndE8->model20 != 0) {
            h = sub_00035D80(g_playerObj, 0x45, 3);
            sub_000F5D40(v, m->pos14);
            v[1] -= 12.0f;
            sub_00034E00(h, v, m1_fx378198, m1_fx378188);
            m1_FxScale034DA0(h, 2.0f);
        }
        sub_000494D0(0x49, m->pos14, 0);
        m->phase10++;
        break;
    case 9:
        sub_000C9280(m);
        m->t4 += m1_frameTime42C858;
        if (m->t4 >= 300.0f)
            m1_MotReset0C7340(m);
        break;
    }
}
