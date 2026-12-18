/* Area m1, file 762: 16-link chain simulation (0x000D6240). Names inferred.
   A chain (hair, tail or rope) hangs from an attach point on its owner: each link
   gets gravity, damping and a stretch pull, is kept off a sphere, constrained to the
   previous link, and finally the owner's bone list is aimed down the chain. */
#include <stdint.h>
#include <xmmintrin.h>

typedef struct M1ChainNode762 {
    float    mtx[16];                       /* +0x00 bone matrix rows */
    uint8_t  _40[0x88 - 0x40];
    struct M1ChainNode762 *next;            /* +0x88 */
    int32_t  kind;                          /* +0x8C  10 = chain bone */
} M1ChainNode762;
typedef struct M1ChainHost762 {
    uint8_t  _00[0x30];
    float    pos[4];                        /* +0x30 */
    uint8_t  _40[0x88 - 0x40];
    M1ChainNode762 *bones;                  /* +0x88  first child; its next is the first bone */
} M1ChainHost762;
typedef struct M1Chain762 {
    uint32_t flags;                         /* +0x000 bit 3: no bone bend; bit 30: reset */
    uint8_t  _004[0x24 - 0x04];
    float    follow;                        /* +0x024 pull back toward the rest shape */
    float    stretch;                       /* +0x028 pull when a link is over length */
    float    damp;                          /* +0x02C velocity damping */
    float    stiff;                         /* +0x030 */
    uint8_t  _034[0x38 - 0x34];
    float    restLen;                       /* +0x038 */
    float    gravity;                       /* +0x03C */
    float    taper;                         /* +0x040 stretch fall-off along the chain */
    float    attachDrop;                    /* +0x044 attach point below the owner origin */
    float    linkArg[15];                   /* +0x048 per-link stiffness */
    float    link[16][4];                   /* +0x084 link positions */
    float    vel[16][4];                    /* +0x184 link velocities */
    uint8_t  _284[0x294 - 0x284];
    float    rest[16][4];                   /* +0x294 rest positions for the bones */
    float    tipPull;                       /* +0x394 */
    float    tipLen;                        /* +0x398 > 0: straighten toward the sphere */
    float    center[4];                     /* +0x39C sphere centre */
    uint8_t  _3AC[0x3B8 - 0x3AC];
    float    pushLimit;                     /* +0x3B8 */
    uint32_t pushFlags;                     /* +0x3BC bit 0: sphere push on */
    float    pushRate;                      /* +0x3C0 */
    float    pushMin;                       /* +0x3C4 */
} M1Chain762;

extern float a50_frameUnits;                /* 0x0042C858 */
void   sub_001B1F70(float *m, M1ChainHost762 *o);            /* world matrix */
void   sub_000F5D40(void *d, const void *s);                  /* vec4 copy */
void   m1_VecXform1AD9B0(float *d, const float *m, const float *v);
void   sub_001AD9F0(float *d, const float *a, const float *b);   /* d = a - b */
double m1_VecLen082D70d(const float *v);                      /* 0x82D70; on x87 */
double aac_Dot3d(const float *a, const float *b);             /* 0x1AD9D0; on x87 */
void   r4e_VecNormalize3(float *d, const float *s);
void   sub_001ADBA0(float *d, const float *s, float k);        /* d = s * k */
void   sub_001ADAF0(float *d, const float *a, const float *b); /* d = a + b */
void   m1_PushOutD4F20(float *p, float a, float b, float *c, float *v, float *n);  /* regargs c=EAX v=ESI n=EDI */
void   m1_PushOutD4F20b(float *p, float a, float b, float *c, float *v, float *n); /* same; keeps the fixed-size call apart */
void   sub_000D5050(float *m, float a, float stiff, float *p, float *c, float *n);   /* regargs p=EAX c=EDI n=ESI */
void   sub_000D60F0(M1Chain762 *h);
void   sub_001ADA40(float *d, const float *s);                 /* matrix copy */
void   sub_001AE060(float *d, const float *s);                 /* matrix inverse */
void   sub_00082F00(float *m, const float *dir);               /* matrix from a direction */
void   r4e_MatIdentity(float *m);
void   m1_MatMul1AD7C0(float *d, const float *a, const float *b);
void   sub_001ADC60(float *d, const float *a, const float *b, float t);   /* vec4 lerp */

void m1_ChainStepD6240(M1ChainHost762 *o, M1Chain762 *h)
{
    float m[16];        /* owner matrix; row 3 = attach position */
    float inv[16], rot[16], dirm[16], tmp[16], unit[16], bend[16];
    float t4[16];       /* rows: work vector, side, forward, next bone offset */
    float p[16][4];     /* new link positions */
    float v[4], w[4], x[4], b[4], c[4];
    float s, k, d;
    int i;
    float *q;
    float *pp, *vel;
    M1ChainNode762 *e;

    sub_001B1F70(m, o);
    sub_000F5D40(&m[12], o->pos);
    m[15] = 1.0f;
    sub_000F5D40(b, &m[12]);
    v[0] = 0.0f;
    v[1] = 0.0f;
    v[2] = 0.0f - h->attachDrop;
    v[3] = 1.0f;
    m1_VecXform1AD9B0(c, m, v);
    if (h->flags & 0x40000000) {
        for (i = 0; i < 16; i++)
            sub_000F5D40(h->link[i], c);
        h->flags &= ~0x40000000u;
    }
    q = h->linkArg;
    pp = p[0];
    vel = h->vel[0];
    for (i = 0; i < 16; i++, q++, pp += 4, vel += 4) {
        float *lk;
        vel = *(float *volatile *)&vel;   /* keeps the link pointer an lea off vel */
        lk = vel - 0x40;
        s = 1.0f / (_mm_cvtss_f32(_mm_mul_ss(_mm_cvtsi32_ss(_mm_setzero_ps(), i),
                                             _mm_set_ss(0.0666666701f))) * h->taper + 1.0f);
        sub_001AD9F0(v, c, lk);
        d = (float)(m1_VecLen082D70d(v) - h->restLen);
        if ((double)d > 0.0f) {
            r4e_VecNormalize3(v, v);
            sub_001ADBA0(v, v, h->stretch * s * d);
            sub_001ADAF0(vel, vel, v);
        }
        vel[1] += h->gravity;
        sub_001ADBA0(vel, vel, h->damp);
        vel[3] = 1.0f;
        if (i < 15 && (h->pushFlags & 1) && h->pushLimit > h->pushMin) {
            float y[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
            float z[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
            x[0] = 0.0f; x[1] = 0.0f; x[2] = 0.0f; x[3] = 1.0f;
            sub_001AD9F0(x, h->center, lk);
            sub_001AD9F0(y, c, b);
            sub_000F5D40(z, vel);
            z[1] = 0.0f;
            y[1] = 0.0f;
            x[1] = 0.0f;
            r4e_VecNormalize3(x, x);
            r4e_VecNormalize3(y, y);
            r4e_VecNormalize3(z, z);
            if (aac_Dot3d(x, y) > 0.0f && aac_Dot3d(x, z) > 0.0f) {
                sub_001AD9F0(x, h->center, lk);
                r4e_VecNormalize3(x, x);
                sub_001ADBA0(x, x, h->pushRate / (a50_frameUnits * 16.0f) * 1.20000005f);
                sub_001ADAF0(vel, vel, x);
            }
        }
        sub_001ADAF0(v, lk, vel);
        sub_001AD9F0(v, c, v);
        sub_001ADBA0(v, v, h->follow);
        sub_001ADAF0(lk, lk, v);
        lk[3] = 1.0f;
        sub_001ADAF0(pp, lk, vel);
        pp[3] = 1.0f;
        if (i < 15 && (h->pushFlags & 1) && h->pushLimit > h->pushMin) {
            w[0] = 0.0f; w[1] = 0.0f; w[2] = 0.0f; w[3] = 1.0f;
            sub_001AD9F0(w, h->center, pp);
            k = (float)(m1_VecLen082D70d(w) / ((double)a50_frameUnits * 16.0f) * 1.5f);
            m1_PushOutD4F20(pp, k, k, c, v, b);
        } else {
            m1_PushOutD4F20b(pp, 10.0f, 10.0f, c, v, b);
        }
        sub_001ADAF0(*(float *volatile *)&pp, pp, v);   /* reload keeps one shared add after both push-outs */
        pp[3] = 1.0f;
        if (i < 15)
            sub_000D5050(&m[12], *q, h->stiff, pp, c, b);
    }
    if (h->tipLen > 0.0f) {
        sub_001AD9F0(w, p[15], p[14]);
        d = (float)m1_VecLen082D70d(w);
        sub_001AD9F0(v, h->center, p[14]);
        r4e_VecNormalize3(v, aac_Dot3d(v, v) > 0.0f ? v : w);
        sub_001ADBA0(w, v, 0.0f - (h->tipPull + 0.00999999978f));
        sub_001ADAF0(t4, h->center, w);
        sub_001ADBA0(v, v, d);
        sub_001ADAF0(v, t4, v);
        sub_001AD9F0(v, v, p[15]);
        sub_001ADBA0(v, v, h->tipLen);
        sub_001ADAF0(p[15], p[15], v);
        p[15][3] = 1.0f;
        sub_001ADAF0(h->link[15], h->link[15], v);
        h->link[15][3] = 1.0f;
        sub_001AD9F0(t4, t4, p[14]);
        for (i = 14; i > -1; i--) {
            sub_001ADBA0(v, t4, _mm_cvtss_f32(_mm_mul_ss(_mm_cvtsi32_ss(_mm_setzero_ps(), i),
                                                         _mm_set_ss(0.0714285746f))) * h->tipLen);
            sub_001ADAF0(p[i], p[i], v);
            p[i][3] = 1.0f;
            sub_001ADAF0(h->link[i], h->link[i], v);
            h->link[i][3] = 1.0f;
        }
    }
    sub_000F5D40(b, &m[12]);
    v[0] = 0.0f;
    v[1] = 0.0f;
    v[2] = 0.0f - h->attachDrop;
    v[3] = 1.0f;
    m1_VecXform1AD9B0(c, m, v);
    vel = h->link[0];
    pp = p[0];
    for (i = 0; i < 16; i++, vel += 4, pp += 4) {
        float *vp;
        m1_PushOutD4F20(pp, 10.0f, 10.0f, c, v, b);
        sub_001ADAF0(pp, pp, v);
        vp = *(float *volatile *)&vel + 0x40;      /* velocity row from the link pointer */
        pp[3] = 1.0f;
        vp[-0x40 + 3] = 1.0f;
        sub_001AD9F0(vp, pp, vel);
        vp[3] = 1.0f;
        sub_000F5D40(vel, pp);
        if (i < 15)
            sub_000D5050(&m[12], 1.0f, 1.0f, vel, c, b);
    }
    sub_000D60F0(h);
    sub_001ADA40(rot, m);
    rot[12] = 0.0f;
    rot[13] = 0.0f;
    rot[14] = 0.0f;
    rot[15] = 1.0f;
    sub_001AE060(inv, m);
    inv[12] = 0.0f; inv[13] = 0.0f; inv[14] = 0.0f; inv[15] = 1.0f;
    t4[12] = 0.0f; t4[13] = 0.0f; t4[14] = 0.0f; t4[15] = 1.0f;
    sub_000F5D40(b, &m[12]);
    pp = h->rest[0];
    for (i = 0, e = o->bones->next; e && e->kind == 10 && i < 16; i++, pp += 4, e = e->next) {
        sub_001AD9F0(t4, pp, b);
        sub_001ADBA0(t4, t4, -1.0f);
        t4[3] = 1.0f;
        m1_VecXform1AD9B0(v, inv, t4);
        v[3] = 1.0f;
        sub_00082F00(dirm, v);
        if (i > 11 && !(h->flags & 8)) {
            r4e_MatIdentity(unit);
            sub_000F5D40(w, t4);
            if (0.0f >= w[2] * w[2] + w[0] * w[0])
                w[2] = 9.99999975e-06f;
            sub_00082F00(tmp, w);
            m1_MatMul1AD7C0(tmp, inv, tmp);
            sub_001AE060(bend, tmp);
            m1_MatMul1AD7C0(bend, bend, dirm);
            k = (float)((double)(i - 11) * 0.25f);
            sub_001ADC60(bend, unit, bend, k);
            sub_001ADC60(&bend[4], &unit[4], &bend[4], k);
            r4e_VecNormalize3(bend, bend);
            r4e_VecNormalize3(&bend[4], &bend[4]);
            bend[8] = 0.0f; bend[9] = 0.0f; bend[11] = 0.0f; bend[10] = 1.0f;
            bend[12] = 0.0f; bend[13] = 0.0f; bend[14] = 0.0f; bend[15] = 1.0f;
            m1_MatMul1AD7C0(dirm, tmp, bend);
        }
        sub_000F5D40(e->mtx, dirm);
        sub_000F5D40(&e->mtx[4], &dirm[4]);
        sub_000F5D40(&e->mtx[8], &dirm[8]);
        sub_000F5D40(&e->mtx[12], &t4[12]);
        t4[12] = 0.0f;
        t4[13] = 0.0f;
        t4[14] = (float)-m1_VecLen082D70d(t4);
        t4[15] = 1.0f;
        m1_MatMul1AD7C0(rot, rot, dirm);
        rot[12] = 0.0f; rot[13] = 0.0f; rot[14] = 0.0f; rot[15] = 1.0f;
        sub_001AE060(inv, rot);
        sub_000F5D40(b, pp);
    }
}
