/* Area m1, file 484: floating pickup step (0x000A5D90). Names inferred. */
#include "m1_seq.h"
#include "m1_jack.h"

extern float a50_frameUnits;              /* 0x0042C858 */
void  r2b_ModelSetColor(void *model, const float *rgba);  /* 0x000D04E0 */
void  sub_000A7B70(M1Actor260 *o);
void  sub_000A7B30(M1Actor260 *o);
void  sub_000A9930(M1Actor260 *o);
void  r2b_SetBit(int bit);                /* 0x000D9AB0 */
int   aab_Rand(void);

#define M1_PI 3.1415927f

/* 0x000A5D90: state 0 shows the pickup (kind 0x4E gets a yellow tint and scale 1.5,
   others scale 2), state 1 waits for flag 0x400 then picks a random side (8 or 9);
   states 8/9 fly it to Jack's hand, shrinking it, and when it is gone set its story bit
   and free it. The spin angle advances every frame and wraps to -pi..pi. */
void m1_PickupStepA5D90(M1Actor260 *o)
{
    float col[4];
    switch (o->state20) {
    case 0:
        o->flags00 |= 2;
        if (o->flags00 & 0x8000000) {
            float k = 2.0f;
            if (o->kind04 == 0x4E) {
                col[0] = 255.0f;
                col[1] = 255.0f;
                col[2] = 64.0f;
                col[3] = 128.0f;
                o->flags00 &= ~2;
                k = 1.5f;
                r2b_ModelSetColor(o->modelD8, col);
            }
            o->f10 = k;
        }
        sub_000A7B70(o);
        o->state20++;
        break;
    case 1:
        if (!(o->flags00 & 0x400))
            break;
        o->t98 = 4.0f;
        o->flags00 |= 0x10;
        o->f9C = 2.0f;
        o->state20 = 8;
        if (!(aab_Rand() & 1))
            o->state20++;
        break;
    case 8:
    case 9:
        if (o->t98 >= 4.0f) {
            float sgn = -1.0f;
            if (o->state20 & 1)
                sgn = 1.0f;
            sub_000CA200(m1_jackRes420E90.node08->part20->bodyC4->bones7F0, o->v40, o->v60, sgn,
                         (2.0f - o->f9C) * 1.5f, o->f9C * 5.0f);
            if (0.8f >= o->f9C)
                o->f10 = o->f9C;
            o->t98 = 0.0f;
            o->f9C -= a50_frameUnits * 0.2f;
            if (0.0f > o->f9C) {
                if (!(m1_jackFlags420010 & 0x80000) && o->bitD0)
                    r2b_SetBit(o->bitD0);
                sub_000A7B30(o);
                sub_000A9930(o);
                o->state20 = -1;
                return;
            }
        } else {
            o->t98 += a50_frameUnits;
        }
        o->f2C = 0.0f;
        break;
    }
    o->angle54 += o->spin90 * a50_frameUnits;
    if (o->angle54 > M1_PI)
        o->angle54 -= 6.2831855f;
    if (-M1_PI > o->angle54)
        o->angle54 += 6.2831855f;
}

void  r4e_VecScale4(float *d, const float *s, float k);

/* 0x000A6040: dropped pickup. State 0 shows it (kind 0x4E yellow, scale 1.5; others scale 2)
   and starts it falling; state 1 bounces it off the floor, keeping 80% of its speed, and
   after three bounces lets it be collected; state 2 waits for flag 0x400 then picks a random
   side (8 or 9); states 8/9 fly it to Jack's hand as in 0xA5D90. The spin angle advances
   every frame and wraps to -pi..pi. */
void m1_PickupDropA6040(M1Actor260 *o)
{
    float col[4];
    float sgn;
    switch (o->state20) {
    case 0:
        sub_000A7B70(o);
        o->flags00 |= 0x12;
        if (o->flags00 & 0x8000000) {
            if (o->kind04 != 0x4E) {
                o->f10 = 2.0f;
            } else {
                col[0] = 255.0f;
                col[1] = 255.0f;
                col[2] = 64.0f;
                o->flags00 &= ~2;
                col[3] = 128.0f;
                o->f10 = 1.5f;
                r2b_ModelSetColor(o->modelD8, col);
            }
        }
        o->v60[1] = -1.0f;
        o->bounces94 = 0.0f;
        o->f2C = 0.0f;
        o->state20++;
        break;
    case 1:
        if (o->v40[1] > o->f34 && o->f2C > o->v60[1] * -1.0f) {
            r4e_VecScale4(o->v60, o->v60, 0.8f);
            o->f2C = 0.0f;
            o->bounces94 += 1.0f;
        }
        if (o->bounces94 >= 3.0f) {
            o->flags00 = (o->flags00 & ~0x10) | 0x100;
            o->state20++;
        }
        break;
    case 2:
        if (!(o->flags00 & 0x400))
            break;
        o->t98 = 4.0f;
        o->flags00 |= 0x10;
        o->f9C = 2.0f;
        o->state20 = 8;
        if (!(aab_Rand() & 1))
            o->state20++;
        break;
    case 8:
    case 9:
        if (o->t98 >= 4.0f) {
            sgn = -1.0f;
            if (o->state20 & 1)
                sgn = 1.0f;
            sub_000CA200(m1_jackRes420E90.node08->part20->bodyC4->bones7F0, o->v40, o->v60, sgn,
                         (2.0f - o->f9C) * 1.5f, o->f9C * 5.0f);
            if (0.8f >= o->f9C)
                o->f10 = o->f9C;
            o->t98 = 0.0f;
            o->f9C -= a50_frameUnits * 0.2f;
            if (0.0f > o->f9C) {
                if (!(m1_jackFlags420010 & 0x80000) && o->bitD0)
                    r2b_SetBit(o->bitD0);
                sub_000A7B30(o);
                sub_000A9930(o);
                o->state20 = -1;
                return;
            }
        } else {
            o->t98 += a50_frameUnits;
        }
        o->f2C = 0.0f;
        break;
    }
    o->angle54 += o->spin90 * a50_frameUnits;
    if (o->angle54 > M1_PI)
        o->angle54 -= 6.2831855f;
    if (-M1_PI > o->angle54)
        o->angle54 += 6.2831855f;
}

void  r4e_VecSub4(float *d, const float *a, const float *b);
void  r4e_VecNormalize3(float *d, const float *s);
float sub_00082D70(const float *v);                         /* length */
void  sub_000F5D40(void *d, const void *s);                 /* 16-byte copy */

/* 0x000A6390: pickup that hops toward Jack. State 0 shows it (as 0xA6040), aims it at Jack's
   hand with an upward speed from the distance, and goes straight on to state 1, which
   keeps that upward speed until it rises past Jack's hand and starts falling, then lets it
   be collected; state 2 waits until Jack is within 20 then picks a random side (8 or 9);
   states 8/9 fly it to Jack's hand as in 0xA5D90. The spin angle advances every frame and
   wraps to -pi..pi. */
void m1_PickupHopA6390(M1Actor260 *o)
{
    float d[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    float up[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    float col[4];
    float len, sgn;
    r4e_VecSub4(d, m1_jackRes420E90.node08->part20->bodyC4->bones7F0, o->v40);
    sub_000F5D40(up, d);
    len = sub_00082D70(d);
    switch (o->state20) {
    case 0:
        sub_000A7B70(o);
        r4e_VecNormalize3(d, d);
        r4e_VecScale4(o->v60, d, 1.0f);
        o->flags00 |= 0x12;
        if (o->flags00 & 0x8000000) {
            if (o->kind04 != 0x4E) {
                o->f10 = 2.0f;
            } else {
                col[0] = 255.0f;
                col[1] = 255.0f;
                col[2] = 64.0f;
                o->flags00 &= ~2;
                col[3] = 128.0f;
                o->f10 = 1.5f;
                r2b_ModelSetColor(o->modelD8, col);
            }
        }
        o->bounces94 = len * 0.0333333351f * 0.4f * -1.0f;
        o->f2C = 0.0f;
        o->state20++;
        /* fall through */
    case 1:
        o->v60[1] = o->bounces94;
        if (o->v40[1] > up[1] && o->f2C > o->bounces94 * -1.0f) {
            o->flags00 &= ~0x10;
            o->v60[1] = 0.0f;
            o->state20++;
            o->f2C = 0.0f;
        }
        break;
    case 2:
        if (!(20.0f > len))
            break;
        o->t98 = 4.0f;
        o->flags00 |= 0x10;
        o->f9C = 2.0f;
        o->state20 = 8;
        if (!(aab_Rand() & 1))
            o->state20++;
        break;
    case 8:
    case 9:
        if (o->t98 >= 4.0f) {
            sgn = -1.0f;
            if (o->state20 & 1)
                sgn = 1.0f;
            sub_000CA200(m1_jackRes420E90.node08->part20->bodyC4->bones7F0, o->v40, o->v60, sgn,
                         (2.0f - o->f9C) * 1.5f, o->f9C * 5.0f);
            if (0.8f >= o->f9C)
                o->f10 = o->f9C;
            o->t98 = 0.0f;
            o->f9C -= a50_frameUnits * 0.2f;
            if (0.0f > o->f9C) {
                if (!(m1_jackFlags420010 & 0x80000) && o->bitD0)
                    r2b_SetBit(o->bitD0);
                sub_000A7B30(o);
                sub_000A9930(o);
                o->state20 = -1;
                return;
            }
        } else {
            o->t98 += a50_frameUnits;
        }
        o->f2C = 0.0f;
        break;
    }
    o->angle54 += o->spin90 * a50_frameUnits;
    if (o->angle54 > M1_PI)
        o->angle54 -= 6.2831855f;
    if (-M1_PI > o->angle54)
        o->angle54 += 6.2831855f;
}
