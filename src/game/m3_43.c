/* Area m3, file 43: per-frame update of the hero ring effect (0x00102AC0). Names inferred. */
#include <stdint.h>

typedef struct M3Hero43 { uint8_t unk00[0x60]; float pos60[4]; } M3Hero43;
typedef struct M3Ring43 {
    uint8_t   unk000[0x8C];
    M3Hero43 *hero8C;          /* +0x8C */
    uint8_t   unk090[0x29C - 0x90];
    int32_t   on29C;           /* +0x29C: 1 growing, 2 fading, 0 off */
    int32_t   live2A0[12];     /* +0x2A0 */
    float     r2D0;            /* +0x2D0 radius */
    float     c2D4[4];         /* +0x2D4 centre */
    int32_t   h2E4[12];        /* +0x2E4 segment effect handles */
} M3Ring43;
typedef struct M3Sphere43 { float c[4]; float r; } M3Sphere43;

extern M3Ring43 *m1_scr3F6130;
extern M3Hero43 *g_playerObj;
extern float a50_framesPerSecond;         /* 0x0042C964 */
float sub_001B2770(const float *a, const float *b);              /* flat distance */
int   sub_000F6A80(void);
void  sub_000F5D40(float *d, const float *s);                    /* vec4 copy */
void  sub_001AD940(float *m);                                    /* identity */
void  sub_001AD8E0(float *d, const float *m, float a);           /* rotate about Y */
void  sub_001AD9B0(float *d, const float *m, const float *v);    /* transform */
void  sub_001ADAF0(float *d, const float *a, const float *b);    /* d = a + b */
void  sub_00033880(int h, float *m);
void  sub_00034DD0(int h, float *pos, float *dir, float *up);
void  m1_FxTint034D30(int fx, float r, float g, float b, float a);
int   sub_00191D50(float lo, float hi, float r, const float *c);
void  sub_001AD9F0(float *d, const float *a, const float *b);    /* d = a - b */
float sub_001A3EC0(float y, float x);                            /* atan2 */
int   sub_000F61D0(void *o, const void *sph, int a, float *out);
void  aab_Free33A40(int h);

/* 0x00102AC0: while the ring is on, place each live segment (30 degrees
   wide) on the ring edge 7 units down, fade it in state 2, retire segments
   that leave the arena or hit the player (when the player is above -30, inside
   the ring and not excused), then grow the ring by 80 per second: state 2
   past radius 80, everything off past 85. */
void m3_RingUpdate102AC0(void)
{
    M3Ring43 *s = m1_scr3F6130;
    int32_t *on = &s->on29C;
    float down[4], m[16], t[4], w[4];
    M3Sphere43 sph;
    float *ppos;
    int32_t *ph, *volatile p;            /* volatile walk pointer keeps the handle array as the loop base */
    int hit, i, h, n;
    float lo, hi, mid, ang;

    if (!*on)
        return;
    down[0] = 0.0f; down[1] = -1.0f; down[2] = 0.0f; down[3] = 1.0f;
    ppos = g_playerObj->pos60;
    hit = 1;
    if (g_playerObj->pos60[1] > -30.0f && !(sub_001B2770(ppos, s->c2D4) > s->r2D0) && !sub_000F6A80()) {
        sub_000F5D40(sph.c, s->c2D4);
        sph.r = s->r2D0;
    } else
        hit = 0;
    ph = s->h2E4;
    for (i = 0, p = ph; i < 12; i++, p++) {
        if (!p[-0x11])                  /* live2A0[i] */
            continue;
        h = *p;
        lo = (float)i * 0.5235988f;
        hi = lo + 0.5235988f;
        mid = lo + 0.2617994f;
        if (mid > 3.1415927f)
            mid -= 6.2831855f;
        t[0] = 0.0f; t[1] = 0.0f; t[2] = s->r2D0; t[3] = 0.0f;
        sub_001AD940(m);
        sub_001AD8E0(m, m, mid);
        sub_001AD9B0(t, m, t);
        sub_001ADAF0(t, t, s->c2D4);
        t[1] = -7.0f;
        t[3] = 1.0f;
        sub_00033880(h, m);
        sub_00034DD0(h, t, &m[8], down);
        if (*on == 2)
            m1_FxTint034D30(h, 1.0f, 1.0f, 1.0f, 0.965f);
        if (sub_00191D50(lo, hi, s->r2D0, s->c2D4))
            p[-0x11] = 0;
        if (hit) {
            sub_001AD9F0(w, ppos, s->c2D4);
            if (0.0f > (ang = sub_001A3EC0(w[0], w[2])))
                ang += 6.2831855f;
            if (ang >= lo && hi >= ang && sub_000F61D0(s->hero8C, &sph, 2, w) != -1)
                p[-0x11] = 0;
        }
        if (!p[-0x11] && *p) {
            aab_Free33A40(*p);
            *p = 0;
        }
    }
    s->r2D0 += 80.0f / a50_framesPerSecond;
    if (*on == 1 && s->r2D0 > 80.0f)
        *on = 2;
    if (s->r2D0 > 85.0f) {
        *on = 0;
        p = ph;
        for (n = 12; n; n--, p++) {
            p[-0x11] = 0;
            if (*p) {
                aab_Free33A40(*p);
                *p = 0;
            }
        }
    }
}
