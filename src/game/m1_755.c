/* Area m1, file 755: lock-on marker trigger (0x00100700). Names inferred. */
#include <stdint.h>

typedef struct M1Sph755 { float p[4]; float r; } M1Sph755;
typedef struct M1Hd755 { uint8_t _0[0x20]; uint8_t *m20; } M1Hd755;
typedef struct M1Ctl755 { uint8_t _0[0x94]; M1Hd755 *h94; uint8_t _98[0x1C8 - 0x98]; int16_t armed; } M1Ctl755;
typedef struct M1Ob755 { uint8_t _0[0x60]; float pos60[4]; uint8_t _70[0x130 - 0x70]; int32_t res130; } M1Ob755;

extern M1Ctl755 *m1_ctl3F6128;
extern uint8_t *g_playerObj;
float  rfl_ActorHeading(M1Ob755 *o);
void   sub_000F5D40(float *d, const void *s);
double m1_Cosf1A3EE0d(float a);       /* 0x1A3EE0 / 0x1A3ED0; the value is used on the x87 stack */
double m1_Sinf1A3ED0d(float a);
int    m1_LockOn0F61D0(M1Ob755 *o, M1Sph755 *s, int k, float *out);
void  *sub_00035DD0(M1Hd755 *h, int res, int a, int b);
void   sub_00033880(void *h, float *out);
void   sub_00034DD0(void *h, const float *pos, const float *m, const float *col);
void   sub_000F8270(M1Ctl755 *c);
int    sub_000494D0(int id, void *pos, int c);
int    afc_NodeActive(M1Ob755 *o);
void   afc_ChangeState(M1Ob755 *o, int a, int st);
void   sub_000F3D10b(M1Ob755 *o, int a, int st);   /* same function; keeps both calls */

/* 0x00100700: probe a 4-unit sphere 3.5 units ahead of the actor; when nothing is
   armed and the probe hits, show the lock-on marker at Jack (10 units lower) and play
   sound 0x14C, then mark armed. While the node is active switch it to state 0x1F
   (armed) or 0x20. */
void m1_LockProbe100700(M1Ob755 *o, int a)
{
    M1Ctl755 *c = m1_ctl3F6128;
    M1Hd755 *h;
    float yaw;
    M1Sph755 s;
    float col[4];
    float at[4];
    float out[4];
    float m[16];
    void *fx;

    yaw = rfl_ActorHeading(o);
    h = c->h94;
    sub_000F5D40(s.p, h->m20 + 0x70);
    s.p[0] = (float)(m1_Cosf1A3EE0d(yaw) * 3.5f + s.p[0]);
    s.p[2] = (float)(m1_Sinf1A3ED0d(yaw) * 3.5f + s.p[2]);
    s.r = 4.0f;
    if (c->armed == 0 && m1_LockOn0F61D0(o, &s, 0, out) != -1) {
        col[0] = 0.0f;
        col[1] = 1.0f;
        col[2] = 0.0f;
        col[3] = 1.0f;
        sub_000F5D40(at, g_playerObj + 0x60);
        at[1] -= 10.0f;
        fx = sub_00035DD0(h, o->res130, 0, 1);
        sub_00033880(fx, m);
        sub_00034DD0(fx, at, m + 8, col);
        sub_000F8270(c);
        sub_000494D0(0x14C, o->pos60, 1);
        c->armed = 1;
    }
    if (afc_NodeActive(o)) {
        if (c->armed)
            afc_ChangeState(o, a, 0x1F);
        else
            sub_000F3D10b(o, a, 0x20);
    }
}
