/* Area m1, file 470: cutscene camera swing. Names inferred. */
#include "oogie.h"
#include "m1_curve.h"

extern float m1_statF41FFD4;      /* g_stats +0x114 */
extern float a50_frameUnits;      /* 0x42C858 */
void  sub_000DDF20(float *v, int *r);
void  sub_0019BE90(int v);
void  sub_0019BEB0(int v);
void  sub_000D1D00(PlayerStats *p);
void  sub_000D1CA0(PlayerStats *p, float *pos);
void  sub_001AD9F0(float *d, const float *a, const float *b);   /* d = a - b */
void  sub_001AD7E0(float *d, const float *s);                   /* normalise */
void  sub_001ADBA0(float *d, const float *s, float k);          /* d = s * k */
void  sub_001ADAF0(float *d, const float *a, const float *b);   /* d = a + b */
void  sub_001ADCD0(float *d, const float *to, const float *from, float t);
void  sub_000CF330(PlayerStats *p, const float *v, float k);
void  sub_000D1930(PlayerStats *p);
void     PlayerObj_SetFlags(PlayerObj *p, uint32_t lo, uint32_t hi);
uint32_t PlayerObj_TestFlags(PlayerObj *p, uint32_t mask, int high);
void     PlayerObj_ClearFlags22(PlayerObj *p);
void     PlayerObj_SetAnim(PlayerObj *p, int anim);

/* 0xAE0A0: scripted step that swings Jack between two fixed points. kind 0 resets, kind 1
   starts at step 10, kind 3 ends; otherwise run step st[1]: 10 places Jack at the first point
   facing away from the second and lays a three-key path (start, raised midpoint, end) on the
   x/y/z curves; 11 starts animation 0x85; 12 moves Jack along the path until t reaches 1;
   13 clears his flags; 14 waits for flag 0x200000, then step 99 resets. */
int m1_SwingStep0AE0A0(int kind, int *st) {
    float a[4] = { 959.854f, -30.695f, -60.711f, 1.0f };
    float b[4] = { 923.40802f, -40.745f, -81.249f, 1.0f };
    float d[4], m[4], p[4];
    M1Path *s;
    int r;
    if (kind == 0) {
        st[0] = 0;
        st[1] = 0;
        return 1;
    }
    if (kind == 1) {
        st[0] |= 1;
        st[1] = 10;
        return 1;
    }
    if (kind == 3) {
        st[0] = 0;
        st[1] = 0;
        return 0;
    }
    switch (st[1]) {
    case 10:
        sub_000DDF20(d, &r);
        if (r != 2)
            goto done;
        sub_0019BE90(3);
        sub_000D1D00(&g_stats);
        PlayerObj_SetFlags(&g_stats, 0x3800000, 0);
        sub_000D1CA0(&g_stats, a);
        sub_001AD9F0(d, b, a);
        d[1] = 0.0f;
        sub_001AD7E0(d, d);
        sub_001ADBA0(d, d, 100.0f);
        sub_001ADAF0(d, d, a);
        sub_000CF330(&g_stats, d, 1.0f);
        sub_001ADCD0(m, b, a, 0.7f);
        m[1] -= 30.0f;
        s = &m1_paths424040[0];
        sub_00062050(&s->c[0], s->buf[0], 3);
        s->c[0].v[0] = a[0];
        s->c[0].v[1] = m[0];
        s->c[0].v[2] = b[0];
        s->c[0].t[0] = 0.0f;
        s->c[0].t[1] = 0.5f;
        s->c[0].t[2] = 1.0f;
        sub_00061C50(&s->c[0], 3);
        sub_00062050(&s->c[1], s->buf[1], 3);
        s->c[1].v[0] = a[1];
        s->c[1].v[1] = m[1];
        s->c[1].v[2] = b[1];
        s->c[1].t[0] = 0.0f;
        s->c[1].t[1] = 0.5f;
        s->c[1].t[2] = 1.0f;
        sub_00061C50(&s->c[1], 3);
        sub_00062050(&s->c[2], s->buf[2], 3);
        s->c[2].v[0] = a[2];
        s->c[2].v[1] = m[2];
        s->c[2].v[2] = b[2];
        s->c[2].t[0] = 0.0f;
        s->c[2].t[1] = 0.5f;
        s->c[2].t[2] = 1.0f;
        sub_00061C50(&s->c[2], 3);
        s->t = 0.0f;
        s->dt = a50_frameUnits * 0.016666668f;
        st[1]++;
        break;
    case 11:
        PlayerObj_SetAnim(&g_stats, 0x85);
        st[1]++;
        /* fall through */
    case 12:
        s = &m1_paths424040[0];
        s->t = s->dt + s->t;
        if (s->t > 1.0f)
            s->t = 1.0f;
        p[0] = sub_00062080(&s->c[0], s->t);
        p[1] = sub_00062080(&s->c[1], s->t);
        p[2] = sub_00062080(&s->c[2], s->t);
        p[3] = 1.0f;
        sub_000D1CA0(&g_stats, p);
        if (s->t >= 1.0f)
            st[1]++;
        break;
    case 13:
        PlayerObj_ClearFlags22(&g_stats);
        sub_000D1930(&g_stats);
        m1_statF41FFD4 = 1.2f;
        st[1]++;
        break;
    case 14:
        if (!PlayerObj_TestFlags(&g_stats, 0x200000, 0))
            break;
        sub_0019BEB0(3);
    done:
        st[1] = 99;
        break;
    case 99:
        st[0] = 0;
        st[1] = 0;
        return 0;
    }
    return 1;
}
