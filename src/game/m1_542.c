/* Area m1, file 542: thrown-head projectile state step (0x93450). Names inferred. */
#include <stdint.h>
#include <xmmintrin.h>
#include "m1_enemy.h"

/* Projectile carried by an actor (owner at +0x120). */
typedef struct M1Shot542 {
    uint32_t flags;           /* +0x00 0x20 flying, 0x80 done, 0x400 skip one frame */
    uint8_t  unk04[0x40 - 0x04];
    int32_t  state;           /* +0x40 */
    uint8_t  unk44[0x4C - 0x44];
    float    f4C;             /* +0x4C */
    float    base50[4];       /* +0x50 launch point */
    float    rest60[4];       /* +0x60 rest position */
    float    pos70[4];        /* +0x70 */
    float    rot80[4];        /* +0x80 rot80[1] spins */
    float    vel90[4];        /* +0x90 */
    float    accA0[4];        /* +0xA0 */
    float    launchB0[4];     /* +0xB0 */
    uint8_t  unkC0[0x120 - 0xC0];
    M1Actor *owner;           /* +0x120 */
} M1Shot542;

void  sub_000F5D40(float *d, const float *s);
void  m1_LockMark0C56B0(M1Actor *o);
void  m1_WrapAngleA35B0(float *a, M1Actor *o);
void  aab_Vec1AD9F0(float *d, const float *a, const float *b);
float aab_Use82D70(const float *v);
void  sub_000A41D0(M1Shot542 *o, int k);
int   sub_00049700(int id, int r, int g, int b, const void *pos, int a, float size, int c);

/* 0x00093450: state 0 takes the launch velocity (skips one frame on flag 0x400); states 1/2
   spin the shot and wrap the angle; state 1 bounces off the ground (sound 0x298, velocity
   damped, state 2) or flies until 2000 units from the start; touching a wall (contact 0x18)
   or flying too far puts it at state 10, which parks it on the owner and marks it done.
   (regargs: none) */
void m1_ShotStep93450(M1Shot542 *o)
{
    M1Actor *ow = o->owner;
    float d[4];
    uint8_t c;

    switch (o->state) {
    case 0:
        if (o->flags & 0x400) {
            o->flags &= ~0x400u;
            return;
        }
        sub_000F5D40(o->vel90, o->launchB0);
        o->state++;
        return;
    case 1:
        m1_LockMark0C56B0(ow);
        o->rot80[1] = m1_frameTime42C858 * 0.34906587f + o->rot80[1];
        m1_WrapAngleA35B0(&o->rot80[1], ow);
        c = ow->contact;
        if (c & 0x18) {
            o->state = 10;
            return;
        }
        if (c & 6) {
            o->flags &= ~0x20u;
            sub_00049700(0x298, 0x80, 0x80, 0x80, ow->pos, 1, 200.0f, 0);
            sub_00036750(ow, 1);
            o->vel90[0] = m1_frameTime42C858 * -0.1f * o->vel90[0];
            o->vel90[1] = o->vel90[1] - _mm_cvtss_f32(_mm_mul_ss(_mm_set_ss(m1_frameTime42C858), _mm_set_ss(2.0f)));
            o->vel90[2] = m1_frameTime42C858 * -0.1f * o->vel90[2];
            o->accA0[0] = 0.0f;
            o->accA0[2] = 0.0f;
            o->state = 2;
            return;
        }
        d[0] = 0.0f;
        d[1] = 0.0f;
        d[2] = 0.0f;
        d[3] = 1.0f;
        aab_Vec1AD9F0(d, o->pos70, o->base50);
        if (aab_Use82D70(d) > 2000.0f) {
            sub_000F5D40(o->pos70, o->base50);
            sub_000F5D40(ow->pos, o->base50);
            o->state = 10;
        }
        return;
    case 2:
        m1_LockMark0C56B0(ow);
        o->rot80[1] = m1_frameTime42C858 * 0.34906587f + o->rot80[1];
        m1_WrapAngleA35B0(&o->rot80[1], ow);
        if (ow->contact & 0x18) o->state = 10;
        return;
    case 10:
        o->vel90[0] = 0.0f;
        o->vel90[1] = 0.0f;
        o->vel90[2] = 0.0f;
        o->vel90[3] = 0.0f;
        o->accA0[0] = 0.0f;
        o->accA0[1] = 0.0f;
        o->accA0[2] = 0.0f;
        o->accA0[3] = 0.0f;
        o->f4C = 0.0f;
        sub_000F5D40(o->rot80, o->rest60);
        sub_000F5D40(&ow->pitch, o->rest60);
        sub_00049700(0x298, 0x80, 0x80, 0x80, ow->pos, 1, 200.0f, 0);
        sub_00036750(ow, 0);
        sub_000A41D0(o, -1);
        o->flags &= ~0x20u;
        ow->drawFlags |= 0x20;
        ow->drawFlags &= ~0x40u;
        o->flags |= 0x80;
        return;
    }
}
