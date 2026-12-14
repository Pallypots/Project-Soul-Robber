/* Area b7c, file 6: aim angles toward the player or the camera (0x001726C0). Names inferred. */
#include <stdint.h>

typedef struct B7cTgt6 { uint8_t unk00[0x60]; float pos60[4]; } B7cTgt6;
typedef struct B7cAim6 {
    uint8_t  unk00[0x10];
    B7cTgt6 *tgt10;             /* +0x10 the aiming object */
    int32_t  kind14;            /* +0x14 2 = free aim */
    int32_t  mode18;            /* +0x18 1 = at the player, 2 = at the camera */
} B7cAim6;
typedef struct B7cGun6 { uint8_t unk00[0x70]; float muzzle70[4]; } B7cGun6;

extern uint8_t *m1_coll42C8E4;                  /* camera; eye at +0x184 */
extern uint8_t *g_playerObj;                    /* player; position at +0x60 */
void  sub_000F5D40(float *d, const float *s);
float sub_001B2730(const float *a, const float *b);           /* distance */
float sub_00113290(B7cTgt6 *t, const float *p);              /* yaw toward p */
void  sub_001AD9F0(float *d, const float *a, const float *b); /* d = a - b */
void  sub_001AD7E0(float *d, const float *s);                 /* normalise */
float sub_001A3F50(float x);                                  /* sqrt */
float sub_001AD9D0(const float *a, const float *b);           /* dot */
float sub_001A3F20(float x);                                  /* acos */

/* 0x1726C0: aim at the player (mode 1, 20 units below the player's origin,
   only within 40 units and a -50..20 height band) or at the camera (mode
   2). Store the yaw (within +-70 degrees unless free aim at the camera) and
   the pitch from the muzzle, and return 1; return 0 when out of reach.
   regargs: s=ESI */
int32_t b7c_AimAngles1726C0(B7cAim6 *s, B7cGun6 *g, float *yaw, float *pitch)
{
    float p[4];
    float q[4];
    float d[4];
    float u[4];
    float y, r, c, a;

    switch (s->mode18) {
    case 1:
        sub_000F5D40(p, (float *)(g_playerObj + 0x60));
        sub_000F5D40(q, p);
        q[1] -= 20.0f;
        break;
    case 2:
        sub_000F5D40(p, (float *)(m1_coll42C8E4 + 0x184));
        p[3] = 1.0f;
        sub_000F5D40(q, (float *)(m1_coll42C8E4 + 0x184));
        q[3] = 1.0f;
        break;
    default:
        return 0;
    }
    if (s->mode18 != 2) {
        if (sub_001B2730(s->tgt10->pos60, p) > 40.0f)
            return 0;
        y = p[1] - s->tgt10->pos60[1];
        if (-50.0f > y || y > 20.0f)
            return 0;
    }
    y = sub_00113290(s->tgt10, p);
    if (s->kind14 != 2 || s->mode18 != 2) {
        if (-1.22173047f > y || y > 1.22173047f)
            return 0;
    }
    *yaw = y;
    u[0] = 0.0f;
    u[1] = 0.0f;
    u[2] = -1.0f;
    u[3] = 1.0f;
    sub_001AD9F0(d, q, g->muzzle70);
    sub_000F5D40(u, d);
    sub_001AD7E0(d, d);
    r = sub_001A3F50(u[2] * u[2] + u[0] * u[0]);
    r = 1.0f / r;
    u[0] = r * u[0];
    u[1] = 0.0f;
    u[2] = r * u[2];
    u[3] = 0.0f;
    c = sub_001AD9D0(d, u);
    if (c > 1.0f)
        c = 1.0f;
    else if (-1.0f > c)
        c = -1.0f;
    a = sub_001A3F20(c);
    *pitch = d[1] > 0.0f ? 0.0f - a : a;
    return 1;
}
