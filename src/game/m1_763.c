/* Area m1, file 763: circle the player at a set radius (0x000FA110). Names inferred.
   An enemy that orbits the player: it walks along a heading, steps in or out when
   it is more than 5 units off its radius, turns around when it hits something, and
   keeps its facing in step with the heading. */
#include <stdint.h>

typedef struct M1Obj763 {
    uint8_t  _00[0x54];
    float    yaw;                /* +0x54 */
    uint8_t  _58[0x60 - 0x58];
    float    pos[4];             /* +0x60 */
} M1Obj763;
typedef struct M1Orbit763 {
    uint8_t  _000[0xA0];
    float    probeTime;          /* +0x0A0 time since the last wall probe */
    uint8_t  _0A4[0xB8 - 0xA4];
    float    giveUpZ;            /* +0x0B8 */
    int16_t  done;               /* +0x0BC */
    uint8_t  _0BE[0x144 - 0xBE];
    int16_t  mode;               /* +0x144 0 orbit, 1 step in, 2 step out */
    int16_t  reverse;            /* +0x146 orbit direction */
    float    radius;             /* +0x148 */
    float    rate;               /* +0x14C heading change per frame while orbiting */
    float    heading;            /* +0x150 */
    float    target;             /* +0x154 heading that points around the player */
} M1Orbit763;

extern M1Obj763 *g_playerObj;
extern float a50_frameUnits;     /* 0x0042C858 */
extern float a50_frameSeconds;   /* 0x0042C85C */
float m1_StepSpeed0F7AE0(M1Obj763 *o);
M1Orbit763 *sub_000F5F80(M1Obj763 *o);
float r4_DistanceXZ(const float *a, const float *b);
float sub_000F7720(M1Obj763 *o, const float *pt);   /* signed angle from o to pt */
void  sub_001AD9F0(float *d, const float *a, const float *b);
float m1_Atan2f1A3EC0(float y, float x);
float m1_Cosf1A3EE0(float a);
float m1_Sinf1A3ED0(float a);
void  m1_AngWrap0F5ED0(float *a);
int   m1_ProbeDir0F6510(M1Obj763 *o, float yaw, float dist);

void m1_OrbitStep0FA110(M1Obj763 *o, M1Obj763 *c)
{
    float spd, dist, ang, k, d, y;
    float v[4];
    float ca, sa, cb, sb;
    int near, far, mode;
    M1Orbit763 *st;

    spd = m1_StepSpeed0F7AE0(o);
    st = sub_000F5F80(o);
    dist = r4_DistanceXZ(o->pos, g_playerObj->pos);
    near = st->radius - 5.0f > dist;
    far = dist > st->radius + 5.0f;
    ang = sub_000F7720(o, g_playerObj->pos);
    if (!near && !far) {
        if (st->mode != 0) {
            v[0] = 0.0f;
            v[1] = 0.0f;
            v[2] = 0.0f;
            v[3] = 0.0f;
            k = a50_frameUnits * 0.0872664675f;
            sub_001AD9F0(v, o->pos, g_playerObj->pos);
            if (st->reverse != 0) {
                st->target = -m1_Atan2f1A3EC0(v[0], v[2]);
                if (st->target > 3.14159274f)
                    do st->target -= 6.28318548f; while (st->target > 3.14159274f);
                if (st->mode == 1)
                    goto dec;
                if (st->mode == 2)
                    goto inc;
            } else {
                st->target = 3.14159274f - m1_Atan2f1A3EC0(v[0], v[2]);
                if (st->target > 3.14159274f)
                    do st->target -= 6.28318548f; while (st->target > 3.14159274f);
                if (st->mode == 1) {
inc:
                    st->heading = k + st->heading;
                    if (st->heading > 3.14159274f)
                        st->heading -= 6.28318548f;
                } else if (st->mode == 2) {
dec:
                    st->heading = st->heading - k;
                    if (-3.14159274f > st->heading)
                        st->heading += 6.28318548f;
                }
            }
            o->pos[0] += m1_Cosf1A3EE0(st->heading) * spd;
            o->pos[2] += m1_Sinf1A3ED0(st->heading) * spd;
            ca = m1_Cosf1A3EE0(st->target);
            sa = m1_Sinf1A3ED0(st->target);
            cb = m1_Cosf1A3EE0(st->heading);
            sb = m1_Sinf1A3ED0(st->heading);
            d = m1_Atan2f1A3EC0(ca, sa) - m1_Atan2f1A3EC0(cb, sb);
            m1_AngWrap0F5ED0(&d);
            mode = st->mode;
            if (st->reverse != 0) {
                if (mode == 1) {
                    if (0.0f >= d) goto snap;
                } else if (mode == 2) {
                    if (d >= 0.0f) goto snap;
                }
            } else if (mode == 1) {
                if (d >= 0.0f) goto snap;
            } else if (mode == 2) {
                if (0.0f >= d) goto snap;
            }
            goto probe;
snap:
            st->mode = 0;
            st->heading = st->target;
            st->rate = m1_StepSpeed0F7AE0(o) / (st->radius * 6.28318548f) * 6.28318548f;
        } else {
            if (st->reverse != 0) {
                st->heading = st->heading - st->rate;
                if (-3.14159274f > st->heading)
                    st->heading += 6.28318548f;
            } else {
                st->heading = st->rate + st->heading;
                if (st->heading > 3.14159274f)
                    st->heading -= 6.28318548f;
            }
            o->pos[0] += m1_Cosf1A3EE0(st->heading) * spd;
            o->pos[2] += m1_Sinf1A3ED0(st->heading) * spd;
        }
    } else {
        k = a50_frameUnits * 0.0872664675f;
        if (ang > k)
            ang = k;
        else if (0.0f - k > ang)
            ang = 0.0f - k;
        if (near)
            st->heading += ang;
        else if (far)
            st->heading -= ang;
        m1_AngWrap0F5ED0(&st->heading);
        o->pos[0] += m1_Cosf1A3EE0(st->heading) * spd;
        o->pos[2] += m1_Sinf1A3ED0(st->heading) * spd;
        if (near) {
            if (r4_DistanceXZ(o->pos, g_playerObj->pos) >= st->radius - 5.0f)
                st->mode = 1;
        } else if (far) {
            if (st->radius + 5.0f >= r4_DistanceXZ(o->pos, g_playerObj->pos))
                st->mode = 2;
        }
    }
probe:
    if (st->probeTime > 0.800000012f) {
        y = -o->yaw - 1.57079637f;
        m1_AngWrap0F5ED0(&y);
        if (m1_ProbeDir0F6510(o, y, 17.0f)) {
            st->heading = st->heading + 3.14159274f;
            st->reverse = st->reverse == 0;
            if (st->heading > 3.14159274f)
                st->heading -= 6.28318548f;
        }
        st->probeTime = 0.0f;
    } else {
        st->probeTime += a50_frameSeconds;
    }
    o->yaw = 0.0f - st->heading - 1.57079637f;
    if (-3.14159274f > o->yaw)
        o->yaw += 6.28318548f;
    if (c->pos[2] > st->giveUpZ)
        st->done = 1;
}
