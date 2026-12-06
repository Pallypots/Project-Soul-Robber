/* Area m1, file 512: actor camera-profile setup. Names inferred. */
#include <stdint.h>
#include <xmmintrin.h>

typedef struct M1CamProf512 { int32_t id; int32_t mode; int32_t sub; int32_t a[3]; int32_t b[3]; int32_t c; } M1CamProf512;
typedef struct M1Cam512 {
    uint8_t unk00[0xC]; uint32_t flagsC; uint8_t unk10[0x90];
    union { struct { int32_t ia0, ia4, ia8; float fac; int32_t ib0, ib4, ib8; float fbc; float fc0; int32_t ic4;
        float fc8, fcc; }; } m;
    int32_t modeD0; uint8_t unkD4[0x14]; int32_t iE8; int32_t iEC; int32_t iF0; int32_t iF4;
    union { float vF8[4]; struct { int32_t _f8; int32_t iFC; }; };
    union { float v108[4]; struct { int32_t _108; int32_t i10C; }; };
    int32_t i118; int32_t i11C; int32_t i120; int32_t i124;
} M1Cam512;
typedef struct M1CamObj512 { uint8_t unk00[4]; int32_t kind4; uint8_t unk08[0xC]; int32_t prof14; int32_t mode18;
    int32_t mode1C; int32_t a20[3]; int32_t b2C[3]; int32_t c38; uint8_t unk3C[0xE4]; M1Cam512 *cam120; } M1CamObj512;

extern int32_t m1_kindCamProf2E18C0[];
extern M1CamProf512 m1_camProfs2E1CB8[];

static __inline void m1_Set4(float *v, float x, float y, float z, float w)
{
    v[0] = x; v[1] = y; v[2] = z; v[3] = w;
}

/* 0x000A1940: look up camera profile id (-1 = the kind's default from 0x2E18C0) in the -1-terminated table at
   0x2E1CB8; when found copy it into the actor (+0x14..+0x38) and set up the actor's camera block: mode, the two
   target rows (with w = 1 and the extra row in mode 1), clear flags 0x40/0x80 (kind 0x1F forces mode 0), reset the
   two orientation vectors and the counters. Unknown ids leave everything alone. */
void m1_CamProfileA1940(M1CamObj512 *o, int32_t id)
{
    int i;
    M1CamProf512 *e;
    if (id == -1)
        id = m1_kindCamProf2E18C0[o->kind4];
    for (i = 0; m1_camProfs2E1CB8[i].id != -1; i++)
        if (m1_camProfs2E1CB8[i].id == id)
            goto found;
    return;
found:
    e = &m1_camProfs2E1CB8[i];
    o->prof14 = id;
    o->mode18 = e->mode;
    o->mode1C = e->sub;
    o->a20[0] = e->a[0];
    o->a20[1] = e->a[1];
    o->a20[2] = e->a[2];
    o->b2C[0] = e->b[0];
    o->b2C[1] = e->b[1];
    o->b2C[2] = e->b[2];
    o->c38 = e->c;
    o->cam120->i124 = 2;
    o->cam120->modeD0 = o->mode1C;
    if (o->mode1C == 1) {
        o->cam120->m.ia0 = o->a20[0];
        o->cam120->m.ia4 = o->a20[1];
        o->cam120->m.ia8 = o->a20[2];
        o->cam120->m.fac = 1.0f;
        o->cam120->m.ib0 = o->b2C[0];
        o->cam120->m.ib4 = o->b2C[1];
        o->cam120->m.ib8 = o->b2C[2];
        o->cam120->m.fbc = 1.0f;
        o->cam120->m.fc0 = 0.0f;
        o->cam120->m.ic4 = o->c38;
        o->cam120->m.fc8 = 0.0f;
        o->cam120->m.fcc = 1.0f;
    } else {
        o->cam120->m.ib0 = o->b2C[0];
        o->cam120->m.ib4 = o->b2C[1];
        o->cam120->m.ia0 = o->a20[0];
        o->cam120->m.ia4 = o->a20[1];
        o->cam120->m.ia8 = o->a20[2];
    }
    o->cam120->flagsC &= ~0x40;
    o->cam120->flagsC &= ~0x80;
    if (o->kind4 == 0x1F)
        o->cam120->modeD0 = 0;
    o->cam120->iEC = 0;
    o->cam120->iE8 = o->b2C[0];
    o->cam120->iF0 = 2;
    o->cam120->iF4 = 2;
    m1_Set4(o->cam120->vF8, 0.0f, 0.0f, 0.0f, 1.0f);
    m1_Set4(o->cam120->v108, 0.0f, 0.0f, 0.0f, 1.0f);
    o->cam120->i118 = 0;
    o->cam120->iFC = o->b2C[2];
    o->cam120->i10C = o->c38;
    o->cam120->i11C = 1;
    o->cam120->i120 = 2;
}

typedef struct M1LE512 { uint8_t unk00[4]; uint32_t flags4; uint8_t unk08[0x28]; float v30[4]; float v40[4];
    float f50, f54, f58, f5c, f60, f64, f68, f6c; uint8_t unk70[0x10]; float f80; } M1LE512;
typedef struct M1LS512 { uint8_t unk00[0x278]; M1LE512 *ext278; } M1LS512;
typedef struct M1LO512 { uint8_t unk00[0x30]; void *mdl30; } M1LO512;

extern float m1_frameTime42C858, m1_frameRate42C85C;
int32_t sub_000833E0(void *m);
void sub_000F5D40(float *d, const float *s);
int32_t sub_00145780l(M1LO512 *o, float t);                                  /* 0x145780 */
int  sub_001C7EE1(void);   /* rand */
void r2_BodySetMotionL(M1LS512 *s, float a, int32_t b, int32_t c, float t);   /* 0x11F480 regargs: s=EAX */
int  r2_PlayerOutOfReachL(M1LS512 *obj, M1LO512 *self);   /* 0x120820 regargs: obj=EAX self=ESI */
void sub_0011F2B0l(M1LO512 *obj, int k, M1LS512 *a);        /* 0x11F2B0 regargs: obj=EDI k=EBX */

/* 0x00123F20: a hop attack driven by clip frames: at frame 1 / 10 reset the move blend (1/15 s) with a vertical
   speed of -40 / 0 per frame, at 12 / 32 start the body motion (50 / -30) and rise at 20/s with gravity -10 / -15,
   at 28 / 50 the body motion 0; on clip end pick state 0x11 (out of reach), once at random 0xC (flag 0x100000),
   else 0xF with a 180 timer. */
void m1_HopAttack123F20(M1LO512 *o, M1LS512 *s)
{
    M1LE512 *e = s->ext278;
    M1LE512 *t;
    M1LE512 *volatile t1, *volatile t2;
    float x, y;
    volatile float v;
    if (sub_00145780l(o, 1.0f)) {
        t1 = s->ext278;
        x = m1_frameTime42C858 * 0.0666666701f;
        y = m1_frameRate42C85C * -40.0f;
        sub_000F5D40(t1->v40, t1->v30);
        t1->f58 = 0.0f - y;
        t1->f54 = 0.0f;
        t1->f50 = 0.0f;
        t1->f5c = 1.0f;
        t1->f60 = (x != 1.0f) ? 0.0f : 1.0f;
        t1->f64 = x;
    } else if (sub_00145780l(o, 10.0f)) {
        t2 = s->ext278;
        x = m1_frameTime42C858 * 0.0666666701f;
        y = m1_frameRate42C85C * 0.0f;
        sub_000F5D40(t2->v40, t2->v30);
        t2->f58 = 0.0f - y;
        t2->f54 = 0.0f;
        t2->f50 = 0.0f;
        t2->f5c = 1.0f;
        t2->f60 = (x != 1.0f) ? 0.0f : 1.0f;
        t2->f64 = x;
    } else if (sub_00145780l(o, 12.0f)) {
        r2_BodySetMotionL(s, m1_frameRate42C85C * 50.0f, 0, 0, m1_frameTime42C858 * 0.0666666701f);
        t = s->ext278;
        t->flags4 |= 1;
        t->f68 = -10.0f;
        v = m1_frameRate42C85C * 10.0f;
        t->f6c = v * 2.0f;
    } else if (sub_00145780l(o, 28.0f)) {
        r2_BodySetMotionL(s, m1_frameRate42C85C * 0.0f, 0, 0, m1_frameTime42C858 * 0.0666666701f);
    } else if (sub_00145780l(o, 32.0f)) {
        r2_BodySetMotionL(s, m1_frameRate42C85C * -30.0f, 0, 0, m1_frameTime42C858 * 0.0666666701f);
        t = s->ext278;
        t->flags4 |= 1;
        t->f68 = -15.0f;
        v = m1_frameRate42C85C * 10.0f;
        t->f6c = v * 2.0f;
    } else if (sub_00145780l(o, 50.0f)) {
        r2_BodySetMotionL(s, m1_frameRate42C85C * 0.0f, 0, 0, m1_frameTime42C858 * 0.0666666701f);
    }
    if (!sub_000833E0(o->mdl30))
        return;
    if (r2_PlayerOutOfReachL(s, o)) {
        sub_0011F2B0l(o, 0x11, s);
        return;
    }
    if (!(e->flags4 & 0x100000) && (sub_001C7EE1() & 1)) {
        e->flags4 |= 0x100000;
        sub_0011F2B0l(o, 0xC, s);
        return;
    }
    e->f80 = 180.0f;
    sub_0011F2B0l(o, 0xF, s);
}
