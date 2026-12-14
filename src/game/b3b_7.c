/* Area b3b, file 7: boss particle burst from bone 15 (0x00147780). Names inferred. */
#include <stdint.h>

typedef struct B3bExt7 { uint8_t unk00[0x50]; uint8_t b50; } B3bExt7;
typedef struct B3bBoss7 { uint8_t unk000[0x278]; B3bExt7 *ext278; } B3bBoss7;
typedef struct B3bObj7 { uint8_t unk00[0x20]; float *mtx20; uint8_t unk24[0x60 - 0x24]; float pos60[4]; } B3bObj7;
typedef struct B3bSpr7 { uint8_t unk00[0x20]; float *mtx20; } B3bSpr7;

extern B3bObj7 *g_playerObj;                     /* 0x00420E98 */
extern float a50_frameSeconds;                   /* 0x0042C85C */
void  sub_00145F40(B3bObj7 *o, int bone, float *m);
void  sub_001ADBA0(float *d, const float *s, float k);        /* d = s * k */
void  sub_001ADAF0(float *d, const float *a, const float *b); /* d = a + b */
void  sub_000F5D40(float *d, const float *s);                 /* copy */
void  sub_001AD7E0(float *d, const float *s);                 /* normalise */
void  sub_001ADA60(float *d, const float *a, const float *b); /* cross */
float sub_001B2770(const float *a, const float *b);           /* distance */
float rfl_FacingAngleXZ(B3bObj7 *o, float x, float z);
int   sub_00145800(int a, int b);
int   sub_001C7EE1(void);                                     /* rand */
float sub_001A3F30(float x);                                  /* fabs */
void  sub_001AD8E0(float *m, const float *axis, float ang);   /* rotation about axis */
float sub_00145B60(const float *v);                           /* angle from z */
B3bSpr7 *sub_000ED630(int kind, int slot, const float *pos, const float *rot, int flags);
void  sub_001AD9B0(float *d, const float *m, const float *v); /* d = m * v */
void  sub_0018B660(B3bSpr7 *s, B3bObj7 *o, const float *vel, float spin);

#define B3B_RND7 ((float)sub_001C7EE1() * 3.05185094e-05f)

/* 0x147780: throw `n` sparks (3 for kind 1, 5 for kind 2) from boss bone 15,
   spread around its facing: random angles for kind 1, fixed fans picked by
   distance and facing to the player for kind 2. Speed and spin depend on the
   distance band (60+, 30-60, nearer); flag 0x10 scales the speed by
   1.4..1.6. Any other kind hangs (as the original).
   regargs: b=EAX */
void b3b_SparkBurst147780(B3bBoss7 *b, B3bObj7 *o, int kind)
{
    B3bExt7 *ext = b->ext278;
    float bone[16];
    float off[4];
    float dir[4], up[4], side[4], zero[4];
    float pos[4];
    float rot[16];
    float m[16];
    float rv[4];
    float vel[4];
    float fan[3][5];
    float dist, face, a, s1, s2, spin, t;
    int volatile n;            /* count not known to the loop guard */
    int i, slot;
    B3bSpr7 *sp;
    B3bObj7 *pl;

    sub_00145F40(o, 15, bone);
    if (kind == 1) {
        sub_001ADBA0(off, o->mtx20 + 8, -10.0f);
        n = 3;
    } else if (kind == 2) {
        sub_001ADBA0(off, o->mtx20 + 8, -5.0f);
        off[1] -= 5.0f;
        n = 5;
    } else
        for (;;);
    sub_001ADAF0(pos, bone + 12, off);
    sub_000F5D40(dir, o->mtx20);
    dir[3] = 0.0f;
    dir[1] = 0.0f;
    sub_001AD7E0(dir, dir);
    up[3] = 0.0f;
    up[2] = 0.0f;
    up[0] = 0.0f;
    up[1] = 1.0f;
    sub_001ADA60(side, dir, up);
    pl = g_playerObj;
    zero[0] = 0.0f;
    zero[1] = 0.0f;
    zero[2] = 0.0f;
    zero[3] = 1.0f;
    dist = sub_001B2770(o->pos60, pl->pos60);
    face = rfl_FacingAngleXZ(o, pl->pos60[0], pl->pos60[2]);
    fan[0][0] = 36.0f;  fan[0][1] = 108.0f; fan[0][2] = 180.0f; fan[0][3] = 276.0f; fan[0][4] = 348.0f;
    fan[1][0] = 36.0f;  fan[1][1] = 108.0f; fan[1][2] = 180.0f; fan[1][3] = 252.0f; fan[1][4] = 348.0f;
    fan[2][0] = 60.0f;  fan[2][1] = 132.0f; fan[2][2] = 180.0f; fan[2][3] = 252.0f; fan[2][4] = 324.0f;
    for (i = 0; i < n; i++) {
        slot = sub_00145800(0, 4) + 4;
        if (kind == 1) {
            a = B3B_RND7;
            if (i == 0)
                a = a * 10.0f - 5.0f;
            else if (i == 1)
                a = a * 15.0f;
            else
                a = a * -15.0f;
        } else {
            if (dist >= 60.0f)
                a = fan[0][i];
            else if (2.44346094f < sub_001A3F30(face))
                a = fan[2][i];
            else
                a = fan[1][i];
            a = B3B_RND7 * 12.0f - 6.0f + a;
        }
        a *= 0.0174532924f;
        if (0.0f > a)
            a += 6.28318548f;
        else if (a > 6.28318548f)
            a -= 6.28318548f;
        while (a > 3.14159274f)
            a -= 6.28318548f;
        while (-3.14159274f > a)
            a += 6.28318548f;
        sub_001AD8E0(rot, dir, a);
        sub_000F5D40(rot + 12, pos);
        rv[0] = 0.0f;
        rv[1] = 0.0f;
        rv[2] = 0.0f;
        rv[3] = 1.0f;
        rv[1] = sub_00145B60(rot + 8);
        sp = sub_000ED630(5, slot, rot + 12, rv, 0);
        if (!sp)
            continue;
        if (dist >= 60.0f) {
            s1 = B3B_RND7 * 10.0f + 8.0f;
            s2 = B3B_RND7 * 5.0f + 8.0f;
            t = B3B_RND7 * 40.0f + 20.0f;
        } else if (dist >= 30.0f) {
            s1 = B3B_RND7 * 10.0f + 4.0f;
            s2 = B3B_RND7 * 5.0f + 4.0f;
            spin = 360.0f / (B3B_RND7 * 20.0f + 20.0f) * 0.0174532924f;
            goto fly;
        } else {
            s1 = B3B_RND7 * 10.0f + 1.0f;
            s2 = B3B_RND7 * 5.0f + 1.0f;
            t = B3B_RND7 * 20.0f + 10.0f;
        }
        spin = 360.0f / t * 0.0174532924f;
    fly:
        vel[1] = (0.0f - s1) * 10.0f * a50_frameSeconds;
        vel[2] = (0.0f - s2) * 10.0f * a50_frameSeconds;
        vel[3] = 0.0f;
        vel[0] = 0.0f;
        sub_001AD7E0(m, sp->mtx20);
        sub_001AD7E0(m + 4, sp->mtx20 + 4);
        sub_001AD7E0(m + 8, sp->mtx20 + 8);
        m[12] = 0.0f;
        m[13] = 0.0f;
        m[14] = 0.0f;
        m[15] = 1.0f;
        sub_001AD9B0(vel, m, vel);
        if (ext->b50 & 0x10)
            sub_001ADBA0(vel, vel, B3B_RND7 * 0.200000003f + 1.39999998f);
        sub_0018B660(sp, o, vel, spin);
    }
}
