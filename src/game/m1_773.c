/* Area m1, file 773: sprite list to quads (0x001B5400). Names inferred. */
#include <stdint.h>
#include <xmmintrin.h>

typedef struct M1V4_773 { float x, y, z, w; } M1V4_773;
typedef struct M1Mtx773 { M1V4_773 r[4]; } M1Mtx773;

/* One sprite of a list. */
typedef struct M1Spr773 {
    uint8_t   pad00[0x40];
    M1Mtx773  m40;          /* +0x40 */
    M1V4_773  pos60;        /* +0x60 (overlaps m40.r[2]) */
} M1Spr773;
#define SPR(s, off, T) (*(T *)((uint8_t *)(s) + (off)))

typedef struct M1SprNode773 {
    uint8_t   pad00[0x40];
    M1Mtx773  m40;          /* +0x40 */
    M1V4_773  v80;          /* +0x80; next link at +0x84 */
} M1SprNode773;

typedef struct M1Sprite773 {
    uint8_t  pad00[0x40];
    M1Mtx773 m40;           /* +0x40 own matrix */
    uint8_t  pad80[4];
    struct M1Sprite773 *next84; /* +0x84 */
    uint8_t  pad88[0x1C];
    float    fA4;           /* +0xA4 width */
    float    fA8;           /* +0xA8 height */
    float    fAC;           /* +0xAC alpha */
    uint8_t  padB0[0x18];
    float    fC8;           /* +0xC8 colour r */
    float    fCC;           /* +0xCC g */
    float    fD0;           /* +0xD0 b */
    float    fD4;           /* +0xD4 */
    int32_t  frameD8;       /* +0xD8 texture cell */
    uint8_t  padDC[0x0C];
    float    yawE8;         /* +0xE8 */
} M1Sprite773;

typedef struct M1SprTex773 {
    uint8_t  pad00[0xE8];
    int32_t  cols;          /* +0xE8 */
    int32_t  rows;          /* +0xEC */
} M1SprTex773;

typedef struct M1SprList773 {
    uint8_t      pad00[0xB0];
    uint32_t     flags;     /* +0xB0 */
    uint8_t      padB4[0x10];
    M1Sprite773 *first;     /* +0xC4 */
    uint8_t      padC8[0x50];
    M1SprTex773 *tex;       /* +0x118 */
} M1SprList773;

/* Template for one quad: matrix, size/alpha, colour and four UVs. */
typedef struct M1QuadTmpl773 {
    M1Mtx773 m;             /* +0x00 */
    M1V4_773 size;          /* +0x40 */
    M1V4_773 col;           /* +0x50 */
    M1V4_773 uv[4];         /* +0x60 */
} M1QuadTmpl773;

typedef struct M1Cam773 {
    uint8_t  pad00[0xB0];
    M1V4_773 posB0;         /* +0xB0 */
} M1Cam773;

extern M1Cam773 *m1_g40F334;                /* 0x0040F334 camera */
extern M1V4_773  m1_quadUv378098[4];        /* 0x00378098 corner UVs */
extern M1V4_773  m1_axis3780D8;             /* 0x003780D8 reference axis */

void      sub_001AD940(M1Mtx773 *m);                                  /* identity */
void      sub_001AD8B0(M1Mtx773 *d, const M1Mtx773 *s, float a);      /* rotate x */
void      sub_001AD8E0(M1Mtx773 *d, const M1Mtx773 *s, float a);      /* rotate y */
void      m1_MatMul1AD7C0(void *d, const void *a, const void *b);
void      sub_001AE060(M1Mtx773 *d, const M1Mtx773 *s);
void      m1_VecXform1AD9B0(M1V4_773 *d, const void *a, const void *b);
void      sub_001AD7E0(M1V4_773 *d, const M1V4_773 *a);               /* normalize */
float     sub_001AD9D0(const M1V4_773 *a, const M1V4_773 *b);         /* dot */
float     m1_Acosf1A3F20(float x);
void      sub_001ADAF0(M1V4_773 *d, const M1V4_773 *a, const M1V4_773 *b);
void      sub_001ADA40(M1Mtx773 *d, const M1Mtx773 *s);
void      a19_VecOp(M1V4_773 *d, const M1V4_773 *s);                  /* copy */
M1V4_773 *m1_QuadCorners1B52D0(M1V4_773 *out, const M1QuadTmpl773 *src);
void      sub_001A6D20(int on);
int       r4e_DrawQuadsUP(const void *verts, int count);

static __forceinline float m1_I2F773(int i)
{
    return _mm_cvtss_f32(_mm_cvtsi32_ss(_mm_setzero_ps(), i));
}

/* Size, alpha and colour of sprite s into the template. */
#define QUAD_LOOKS(q, s)                                        \
    (q).size.x = (s)->fA4 * (s)->fAC;                           \
    (q).size.y = (s)->fAC;                                      \
    (q).size.z = (s)->fA8 * (s)->fAC;                           \
    (q).size.w = 1.0f;                                          \
    (q).col.x = (s)->fC8 * scale;                               \
    (q).col.y = (s)->fCC * scale;                               \
    (q).col.z = (s)->fD0 * scale;                               \
    (q).col.w = (s)->fD4

/* UV of cell s->frameD8 in a cols x rows sheet for corner uvp, into dst;
   steps both pointers. */
#define QUAD_UV2(s)                                             \
    a19_VecOp(vdst, vuvp);                                      \
    t = l->tex;                                                 \
    inv = 1.0f / m1_I2F773(t->cols);                            \
    vuvp++;                                                     \
    vdst++;                                                     \
    vdst[-1].x = m1_I2F773((s)->frameD8 % t->cols) * inv + inv * vuvp[-1].x; \
    inv = 1.0f / m1_I2F773(t->rows);                            \
    vdst[-1].y = m1_I2F773((s)->frameD8 / t->cols) * inv + vuvp[-1].y * inv

/* 0x1B5400: turn the sprites of list l into quads at out. Flag 0x10000:
   billboard (camera matrix; with 0x100 only turned about y toward the
   camera), else 0x100: sprite matrices flipped about x, else flipped and
   turned by -yaw. Flag 0x20000 halves the colour. Draws the quads (flag
   0x20000000 picks the draw mode) and returns the end of the block. */
M1V4_773 *m1_SprQuads1B5400(M1V4_773 *out, M1SprList773 *l)
{
    int n;
    volatile float kHalfPi = 1.57079601f, kPi = 3.14159203f;
    volatile uint32_t zmask = 0x20000000;
    float scale;
    M1V4_773 *start;
    M1V4_773 d;
    M1V4_773 nrm;
    float dot;
    M1Mtx773 a;
    M1Mtx773 b;
    M1QuadTmpl773 q;
    M1Sprite773 *s;
    M1SprTex773 *t;
    M1V4_773 *uvp;
    M1V4_773 *dst;
    M1V4_773 *volatile vuvp;
    M1V4_773 *volatile vdst;
    float inv;

    scale = 0.5f;
    if (!(l->flags & 0x20000))
        scale = 1.0f;
    start = out;
    if (l->flags & 0x10000) {
        sub_001AD940(&a);
        sub_001AD8B0(&a, &a, kHalfPi);
        m1_MatMul1AD7C0(&a, &a, &m1_g40F334->posB0);
        a.r[3].w = 0.0f;
        a.r[3].z = 0.0f;
        a.r[3].y = 0.0f;
        a.r[3].x = 0.0f;
        sub_001AE060(&a, &a);
    } else {
        sub_001AD940(&a);
    }
    if (l->flags & 0x10000) {
        s = l->first;
        n = 0;
        if (!s)
            return out;
        do {
            sub_001AD940(&b);
            if (l->flags & 0x100) {
                m1_VecXform1AD9B0(&d, &m1_g40F334->posB0, &SPR(s, 0x60, M1V4_773));
                sub_001AD7E0(&nrm, &d);
                if (!(nrm.z > 0.99f) && !(-0.99f > nrm.z)) {
                    d.z = 0.0f;
                    sub_001AD7E0(&nrm, &d);
                    dot = sub_001AD9D0(&d, &nrm);
                    if (dot > 1e-05f || -1e-05f > dot) {
                        if (d.x > 0.0f)
                            sub_001AD8E0(&b, &b, -m1_Acosf1A3F20(sub_001AD9D0(&m1_axis3780D8, &nrm)));
                        else
                            sub_001AD8E0(&b, &b, m1_Acosf1A3F20(sub_001AD9D0(&m1_axis3780D8, &nrm)));
                    }
                }
            } else {
                sub_001AD8E0(&b, &b, s->yawE8);
                sub_001AD8B0(&b, &b, 3.14f);
            }
            m1_MatMul1AD7C0(&b, &a, &b);
            sub_001ADAF0(&b.r[3], &b.r[3], &SPR(s, 0x70, M1V4_773));
            sub_001ADA40(&q.m, &b);
            QUAD_LOOKS(q, s);
            for (uvp = m1_quadUv378098, dst = q.uv; (int)uvp < (int)(m1_quadUv378098 + 4); uvp++, dst++) {
                a19_VecOp(dst, uvp);
                t = l->tex;
                if (m1_I2F773(t->cols) == 0.0f || m1_I2F773(t->rows) == 0.0f) {
                    dst->y = 0.0f;
                    dst->x = 0.0f;
                } else {
                    inv = 1.0f / m1_I2F773(t->cols);
                    dst->x = m1_I2F773(s->frameD8 % t->cols) * inv + inv * uvp->x;
                    inv = 1.0f / m1_I2F773(t->rows);
                    dst->y = m1_I2F773(s->frameD8 / t->cols) * inv + uvp->y * inv;
                }
            }
            out = m1_QuadCorners1B52D0(out, &q);
            n++;
            s = s->next84;
        } while (s);
    } else if (l->flags & 0x100) {
        sub_001AD940(&a);
        sub_001AD8B0(&a, &a, kPi);
        s = l->first;
        n = 0;
        if (!s)
            return out;
        do {
            m1_MatMul1AD7C0(&q.m, &s->m40, &a);
            QUAD_LOOKS(q, s);
            vuvp = m1_quadUv378098;
            vdst = q.uv;
            do {
                QUAD_UV2(s);
            } while ((int)vuvp < (int)(m1_quadUv378098 + 4));
            out = m1_QuadCorners1B52D0(out, &q);
            n++;
            s = s->next84;
        } while (s);
    } else {
        s = l->first;
        n = 0;
        if (!s)
            return out;
        do {
            sub_001AD940(&a);
            sub_001AD8B0(&a, &a, kPi);
            sub_001AD8E0(&a, &a, 0.0f - s->yawE8);
            m1_MatMul1AD7C0(&q.m, &s->m40, &a);
            QUAD_LOOKS(q, s);
            vuvp = m1_quadUv378098;
            vdst = q.uv;
            do {
                QUAD_UV2(s);
            } while ((int)vuvp < (int)(m1_quadUv378098 + 4));
            out = m1_QuadCorners1B52D0(out, &q);
            n++;
            s = s->next84;
        } while (s);
    }
    if (n == 0)
        return out;
    sub_001A6D20((l->flags & zmask) ? 1 : 0);
    r4e_DrawQuadsUP(start, n);
    sub_001A6D20(1);
    return out + 1;
}
