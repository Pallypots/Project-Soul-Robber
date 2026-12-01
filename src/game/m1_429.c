/* Area m1, file 429: quarter-turn enemy frame step. Names inferred. */
#include <stdint.h>
#include "m1_enemy.h"
#include "m1_game.h"
#include "m1_quarter.h"

extern float m1_frameRate42C85C, m1_fps42C964;
int    sub_000CF6C0(void);                     /* nonzero when the stats event flag is set */
uint8_t *sub_0001D0F0(M1Actor *o, int joint);  /* joint record (position at +0x70) */
void   sub_000F5D40(float *d, const float *s);
void   r4c_SpawnShot1F(M1Actor *owner, const float *p0, const float *p1, float k);
void   m1_QuarterCheck180E00(M1QuarterState *q);   /* regargs: q=EDI */
void   sub_00180EF0(M1QuarterState *q);            /* register input (inferred EDI) */
float  afc_VecLengthXZ(const float *v);
void   m1_NotifyPairs180970(void);

/* 0x001814C0: frame step: mirror the stats event flag in body flag bit 0; fire a shot from
   joint 4 along the velocity every 1/6 s (speed 135 / fps), else count up; unless hit, either
   steer (0x180E00) and cap the flat speed at 62, or count the steering pause down to 0; update
   (0x180EF0); in game mode 4 or once the state time passes its limit notify the pairs, else
   count the state time up. Register inputs of the callees written as ordinary parameters. */
void m1_QuarterStep1814C0(M1Actor *o, M1QuarterAi *ai)
{
    M1QuarterState *q = ai->st;
    float v[4];
    float len, k;
    if (sub_000CF6C0() > 0)
        o->bodyFlags |= 1;
    else
        o->bodyFlags &= ~1u;
    if (q->shotT1C > 0.1666f) {
        sub_000F5D40(v, sub_0001D0F0(o, 4) + 0x70);
        r4c_SpawnShot1F(o, v, q->vel24, 135.0f / m1_fps42C964);
        q->shotT1C = 0.0f;
    } else {
        q->shotT1C += m1_frameRate42C85C;
    }
    if (q->hitC == 0) {
        if (0.0f >= q->cool18) {
            m1_QuarterCheck180E00(q);
            len = afc_VecLengthXZ(q->vel24);
            if (len > 62.0f) {
                k = 62.0f / len;
                q->vel24[0] *= k;
                q->vel24[2] *= k;
            }
        } else {
            q->cool18 -= m1_frameRate42C85C;
            if (0.0f >= q->cool18)
                q->cool18 = 0.0f;
        }
    }
    sub_00180EF0(q);
    if (sub_000E0770()->mode == 4 || q->t10 > q->limit20) {
        m1_NotifyPairs180970();
        return;
    }
    q->t10 += m1_frameRate42C85C;
}
