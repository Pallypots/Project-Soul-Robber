/* Area m1, file 749: flying enemy chase step (0x18F150). Names inferred; register-argument
   callees are written as ordinary C calls per docs/verification.md. */
#include <stdint.h>
#include <xmmintrin.h>

typedef struct M1Bone749 { uint8_t unk00[0x70]; float pos[4]; uint8_t unk80[0x180 - 0x80]; } M1Bone749;
typedef struct M1Rig749 { uint8_t unk00[0xC4]; M1Bone749 *bones; } M1Rig749;
typedef struct M1Obj749 {
    uint8_t   unk00[0x10];
    uint32_t  flags10;      /* +0x10  bit 0 = stats event active */
    uint8_t   unk14[0x20 - 0x14];
    M1Rig749 *rig;          /* +0x20 */
    uint8_t   unk24[0x60 - 0x24];
    float     pos[4];       /* +0x60 */
    uint8_t   unk70[0x128 - 0x70];
    uint32_t  flags128;     /* +0x128 bits 1-2 = blown apart */
} M1Obj749;
typedef struct M1Fly749 {
    uint8_t   unk00[0x0C];
    float     dir[4];       /* +0x0C  heading, turned about Y */
    uint8_t   unk1C[0x2C - 0x1C];
    float     climb[4];     /* +0x2C  [0] also the vertical step */
} M1Fly749;
typedef struct M1Ctl749 {
    uint8_t   unk00[0x5C];
    uint32_t  flags5C;      /* +0x5C  bit 16 = turning hard */
    uint8_t   unk60[0x68 - 0x60];
    int32_t   step;         /* +0x68 */
    uint8_t   unk6C[0x70 - 0x6C];
    float     timer;        /* +0x70 */
    M1Fly749 *fly;          /* +0x74 */
} M1Ctl749;

extern M1Obj749 *g_playerObj;
extern float m1_frameTime42C858, m1_frameRate42C85C;
void  sub_00189DA0(M1Obj749 *o, M1Ctl749 *c, int k);
int   m1_FxAdd0C4DF0(M1Obj749 *unused, int kind, float c0, int arg, float c2, float c3, float c1,
                     const float *src, const float *v1, const float *v2);
int   m1_LockTry18ED40(M1Obj749 *o);                               /* regargs o=ESI */
int   sub_000CF6C0(void);
float sub_001B2770(const float *a, const float *b);                /* distance */
float r3_Measure18E360(const float *a, const float *b, const float *c);   /* regargs a=EAX b=ECX */
void  m1_TurnVecClamped18E540(float a, float lim, float *v);       /* lim=XMM2 v=ESI */
void  m1_TurnVecClamped18E540b(float a, float lim, float *v);      /* alias: keeps the step-1 call apart */
float m1_TangentTurn18E390(const float *from, const float *to, const float *dir, float r); /* from=ECX */
void  r3_Spawn18E5F0(M1Obj749 *o);                                 /* regargs o=EAX */
float sub_001A3F30(float x);                                       /* fabs */
int   sub_001C7EE1(void);
void  sub_000F5D40(float *d, const float *s);

#define M1_K749(k) _mm_cvtss_f32(_mm_set_ss(k))   /* constant loaded from memory */

/* 0x18F150: one step of the flying chase. Blown apart: burst effect and state 7. Locked
   on: state 7. Step 0 closes in on the player (turning hard past 15 degrees until under
   5), matching height within 4; step 1 past 30 away waits 2-5 s and remembers the
   player's chest; step 2 turns toward it, slower when near, for 4 s; step 3 eases the
   turn until the timer runs out, then state 7 and a spawn. */
void m1_FlyChase18F150(M1Obj749 *o, M1Ctl749 *c) {
    M1Fly749 *w = c->fly;
    float v[4], a, d, lim;
    float *p;

    if (o->flags128 & 6) {
        sub_00189DA0(o, c, 7);
        v[0] = v[1] = v[2] = v[3] = 0.0f;
        m1_FxAdd0C4DF0(o, 2, 10.0f, 0, 12.5f, 1.0f, 2.5f, o->pos, v, v);
        return;
    }
    if (m1_LockTry18ED40(o)) {
        sub_00189DA0(o, c, 7);
        return;
    }
    if (sub_000CF6C0() > 0)
        o->flags10 |= 1;
    else
        o->flags10 &= ~1u;
    switch (c->step) {
    case 0:
        if (sub_001B2770(o->pos, g_playerObj->pos) < 20.0f) {
            c->flags5C &= ~0x10000u;
            c->step++;
            return;
        }
        a = r3_Measure18E360(o->pos, g_playerObj->pos, w->dir);
        if (c->flags5C & 0x10000) {
            if (sub_001A3F30(a) < 0.0872664675f)
                c->flags5C &= ~0x10000u;
        } else if (sub_001A3F30(a) >= 0.261799395f)
            c->flags5C |= 0x10000;
        if (c->flags5C & 0x10000)
            m1_TurnVecClamped18E540(a, M1_K749(0.0261799395f), w->dir);
        d = o->pos[1] - g_playerObj->rig->bones[2].pos[1];
        if (d > 4.0f) {
            if (0.0f > w->climb[0])
                o->pos[1] += w->climb[0];
        } else if (-4.0f > d && w->climb[0] > 0.0f)
            o->pos[1] += w->climb[0];
        return;
    case 1:
        if (sub_001B2770(o->pos, g_playerObj->pos) > 30.0f) {
            c->timer = (float)(sub_001C7EE1() % 0xB5 + 0x78) / m1_frameTime42C858 * m1_frameRate42C85C;
            sub_000F5D40(w->climb, g_playerObj->rig->bones[2].pos);
            c->step++;
            return;
        }
        a = r3_Measure18E360(o->pos, g_playerObj->pos, w->dir);
        m1_TurnVecClamped18E540b(a, M1_K749(0.00872664619f), w->dir);
        return;
    case 2:
        p = w->climb;
        a = m1_TangentTurn18E390(p, o->pos, w->dir, 30.0f);
        if (sub_001B2770(o->pos, p) < 30.0f) {
            a *= 0.5f;
        } else {
            lim = m1_frameTime42C858 * 0.0523598790f;
            if (a > lim)
                a = lim;
            if (0.0f - lim > a)
                a = 0.0f - lim;
        }
        m1_TurnVecClamped18E540(a, M1_K749(3.14159274f), w->dir);
        if (0.0f >= c->timer) {
            c->timer = 240.0f / m1_frameTime42C858 * m1_frameRate42C85C;
            *p = a;
            c->step++;
        }
        return;
    case 3:
        if (0.0f >= c->timer) {
            sub_00189DA0(o, c, 7);
            r3_Spawn18E5F0(o);
            return;
        }
        a = 0.00872664619f;
        if (0.0f > w->climb[0])
            a = -0.00872664619f;
        m1_TurnVecClamped18E540(a, M1_K749(0.00872664619f), w->dir);
        return;
    }
}
