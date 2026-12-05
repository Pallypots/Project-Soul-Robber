/* Area m1, file 485: dropped pickup step (0x000A5B10). Names inferred. */
#include "m1_seq.h"
#include "m1_jack.h"

extern float a50_frameUnits;              /* 0x0042C858 */
void  r2b_ModelSetColor(void *model, const float *rgba);  /* 0x000D04E0 */
void  sub_000A7B70(M1Actor260 *o);
void  sub_000A7B30(M1Actor260 *o);
void  sub_000A9930(M1Actor260 *o);
void  aab_Vec1AD9F0(float *out, const float *a, const float *b);   /* out = a - b */
float m1_VecLen082D70(const float *v);
void  r4e_VecNormalize3(float *out, const float *v);
void  r4e_VecScale4(float *out, const float *v, float k);

/* 0x000A5B10: state 0 shows the pickup (as 0xA5D90) and launches it upward; state 1
   lets it bounce on the floor (damping the speed), lights it after a second and waits
   for flag 0x400; state 2 waits two seconds, then homes in on Jack's hand, fading,
   and frees itself when faded or within 2 units. */
void m1_DropStepA5B10(M1Actor260 *o)
{
    float d[4];
    float len;
    switch (o->state20) {
    case 2: {
        M1JackPart *body = m1_jackRes420E90.node08->part20;
        d[3] = 1.0f;
        d[0] = 0.0f;
        d[1] = 0.0f;
        d[2] = 0.0f;
        if (o->spin90 > 2.0f) {
            aab_Vec1AD9F0(d, body->bodyC4->bones7F0, o->v40);
            len = m1_VecLen082D70(d);
            r4e_VecNormalize3(d, d);
            r4e_VecScale4(o->v60, d, 1.5f);
            o->f10 -= 0.04;
            if (0.0f > o->f10 || 2.0f > len) {
                sub_000A7B30(o);
                sub_000A9930(o);
                o->state20 = -1;
            }
            o->f2C = 0.0f;
            return;
        }
        o->spin90 += a50_frameUnits;
        o->f2C = 0.0f;
        return;
    }
    case 1:
        if (o->v40[1] > o->f34 && o->f2C > o->v60[1] * -1.0f) {
            o->f2C = 0.0f;
            r4e_VecScale4(o->v60, o->v60, 0.8f);
            o->t98 *= 0.8f;
        }
        o->spin90 += a50_frameUnits;
        if (o->spin90 > 60.0f)
            o->flags00 |= 0xB00;
        if (!(o->flags00 & 0x400))
            return;
        o->flags00 &= ~0x40;
        break;
    case 0:
        sub_000A7B70(o);
        if (o->flags00 & 0x8000000) {
            if (o->kind04 == 0x4E) {
                float col[4];
                col[0] = 255.0f;
                col[1] = 255.0f;
                col[2] = 64.0f;
                col[3] = 128.0f;
                o->flags00 &= ~2;
                o->f10 = 1.5f;
                r2b_ModelSetColor(o->modelD8, col);
            } else {
                o->f10 = 2.0f;
            }
        }
        o->flags00 |= 0x52;
        o->f08 = 540.0f;
        o->f0C = 540.0f;
        o->v60[1] = -1.0f;
        o->f14 = 15.0f;
        break;
    default:
        return;
    }
    o->state20++;
    o->spin90 = 0.0f;
    o->f2C = 0.0f;
}
