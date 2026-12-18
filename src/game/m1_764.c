/* Area m1, file 764: debug marker overlay (0x000233D0). Names inferred.
   When the overlay is on, every on-screen marker gets a two-part bar (the
   filled part coloured by how full it is, the empty part grey) and a label
   sprite, drawn back to front; two cursor sprites bob on a sine wave. */
#include <stdint.h>
#include <xmmintrin.h>

typedef struct M1Mark764 {
    float    x, y, z;            /* +0x00 screen x, y and depth */
    uint32_t max;                /* +0x0C */
    uint32_t cur;                /* +0x10 */
} M1Mark764;                     /* 0x14 bytes */
typedef struct M1Marks764 {
    uint32_t  n;                 /* +0x00 */
    M1Mark764 m[16];             /* +0x04 */
} M1Marks764;
typedef struct M1Cur764 {
    int32_t  on;                 /* +0x00 */
    int32_t  x, y;               /* +0x04 */
    float    scale;              /* +0x0C */
} M1Cur764;
typedef struct M1Spr764 {
    float    x, y;               /* +0x00 */
    uint8_t  _08[0x1C - 0x08];
    float    sx, sy;             /* +0x1C */
} M1Spr764;

extern uint32_t   m1_hudFlags37F0C8;
extern M1Cur764   m1_cursorA37F0CC;
extern float      m1_hudTime37F0DC;
extern M1Cur764   m1_cursorB37F0E0;
extern M1Marks764 m1_marks37F0F0;
extern M1Spr764   m1_markLabel37F2AC;
extern M1Spr764   m1_cursorSprA37F348;
extern M1Spr764   m1_cursorSprB37F3E4;
extern uint32_t   m1_barColA281CE4[3];
extern uint32_t   m1_barColB281CD8[3];
extern uint8_t    r4c_opt413141, r4c_opt413143;
void  r4j_BlendByFormat(int fmt, int v);
void *m1_RectA0720D0(void *dl, float x, float y, float w, float h, int col, int a, int b, int c, int d);
void *m1_TextDraw017C00(void *dl, void *spr);
float m1_Fmodf1A3F00(float a, float b);
float m1_Sinf1A3ED0(float a);
void  sub_00014E80(M1Spr764 *s);
int   sub_0019BE60(int bit);
void  sub_000720A0(float *t, int a);

static float m1_Deg8f764(int d)       /* (float)d * 8 degrees in radians, SSE */
{
    return _mm_cvtss_f32(_mm_mul_ss(_mm_cvtsi32_ss(_mm_setzero_ps(), d), _mm_set_ss(0.139626339f)));
}

uint32_t *m1_MarkOverlay0233D0(uint32_t *pk)
{
    uint32_t order[16];
    uint32_t n, i, j, t;
    M1Mark764 *mk;
    float s, ox, oy, bw, bh, w, r, x, y, full;
    float ang, fx, fy;
    volatile int col;                  /* indexed colour loads, not one copy per case */
    volatile uint32_t tv;              /* keeps test+jge on the unsigned conversions */
    volatile float hx;                 /* keeps the -0.5 multiply */
    M1Mark764 *volatile vmk;

    if ((m1_hudFlags37F0C8 & 2) && r4c_opt413141) {
        pk[0] = 0x10000002;
        pk[3] = 0x50000002;
        pk[1] = 0;
        pk[2] = 0;
        pk = *(uint32_t *volatile *)&pk + 4;     /* keeps one add per packet row */
        pk[0] = 0x8001;
        pk[1] = 0x10000000;
        pk[2] = 0xE;
        pk[3] = 0;
        pk = *(uint32_t *volatile *)&pk + 4;     /* keeps one add per packet row */
        pk[0] = 0x44;
        pk[1] = 0;
        pk[2] = 0x42;
        pk[3] = 0;
        pk = *(uint32_t *volatile *)&pk + 4;     /* keeps one add per packet row */
        r4j_BlendByFormat(0x44, 0);
        n = m1_marks37F0F0.n;
        for (i = 0; i < n; i++)
            order[i] = i;
        for (i = 0; i < n; i++)
            for (j = i + 1; j < m1_marks37F0F0.n; j++)
                if (m1_marks37F0F0.m[order[j]].z > m1_marks37F0F0.m[order[i]].z) {
                    t = order[i];
                    order[i] = order[j];
                    order[j] = t;
                }
        for (i = 0; i < m1_marks37F0F0.n; i++) {
            vmk = &m1_marks37F0F0.m[order[i]];
            mk = vmk;
            if (!(mk->x > -320.0f && 320.0f > mk->x && mk->y > -256.0f && 256.0f > mk->y))
                continue;
            s = 1.0f - mk->z * 0.00499999989f + 0.5f;
            ox = s * 5.0f;
            oy = s * 5.0f;
            bw = s * 48.5f;
            bh = s * 6.0f;
            tv = mk->max;
            full = (float)tv;
            tv = mk->max - mk->cur;
            w = (float)tv * -48.5f / full * s;
            tv = mk->cur;
            r = (float)tv / full;
            if (r > 0.5f)
                col = 0;
            else if (r > 0.25f)
                col = 1;
            else
                col = 2;
            y = mk->y + oy;
            hx = bw * -0.5f * mk->x * 0.00390625f;
            x = hx + (mk->x + ox);
            if (w + bw > 0.0f)
                pk = m1_RectA0720D0(pk, x, y, w + bw, bh, 0,
                                    m1_barColB281CD8[col], m1_barColB281CD8[col],
                                    m1_barColA281CE4[col], m1_barColA281CE4[col]);
            if (0.0f > w)
                pk = m1_RectA0720D0(pk, x + bw, y, w, bh, 0,
                                    0x80000000, 0x80000000, 0x80000000, 0x80000000);
            m1_markLabel37F2AC.x = x - ox;
            m1_markLabel37F2AC.y = y - oy;
            m1_markLabel37F2AC.sy = s;
            m1_markLabel37F2AC.sx = s;
            pk = m1_TextDraw017C00(pk, &m1_markLabel37F2AC);
        }
    }
    if ((m1_hudFlags37F0C8 & 1) && r4c_opt413143 && m1_cursorA37F0CC.on == 1) {
        ang = m1_Fmodf1A3F00(m1_Deg8f764((int)m1_hudTime37F0DC % 360) + 3.14159274f, 6.28318548f) - 3.14159274f;
        fx = (float)m1_cursorA37F0CC.x;
        if (fx > -288.0f && 288.0f > fx) {
            fy = (float)m1_cursorA37F0CC.y;
            if (fy > -256.0f && 256.0f > fy) {
                m1_cursorSprA37F348.x = fx;
                m1_cursorSprA37F348.y = m1_Sinf1A3ED0(ang) * 8.0f + m1_cursorA37F0CC.y;
                m1_cursorSprA37F348.sy = m1_cursorA37F0CC.scale;
                m1_cursorSprA37F348.sx = m1_cursorA37F0CC.scale;
                pk = m1_TextDraw017C00(pk, &m1_cursorSprA37F348);
                sub_00014E80(&m1_cursorSprA37F348);
            }
        }
    }
    if ((m1_hudFlags37F0C8 & 1) && r4c_opt413143 && m1_cursorB37F0E0.on == 1) {
        ang = m1_Fmodf1A3F00(m1_Deg8f764((int)m1_hudTime37F0DC % 360) + 3.14159274f, 6.28318548f) - 3.14159274f;
        fx = (float)m1_cursorB37F0E0.x;
        if (fx > -288.0f && 288.0f > fx) {
            fy = (float)m1_cursorB37F0E0.y;
            if (fy > -256.0f && 256.0f > fy) {
                m1_cursorSprB37F3E4.x = fx;
                m1_cursorSprB37F3E4.y = m1_Sinf1A3ED0(ang) * 8.0f + m1_cursorB37F0E0.y;
                m1_cursorSprB37F3E4.sy = m1_cursorB37F0E0.scale;
                m1_cursorSprB37F3E4.sx = m1_cursorB37F0E0.scale;
                pk = m1_TextDraw017C00(pk, &m1_cursorSprB37F3E4);
                sub_00014E80(&m1_cursorSprB37F3E4);
            }
        }
    }
    if (!sub_0019BE60(0x8000))
        sub_000720A0(&m1_hudTime37F0DC, 0);
    return pk;
}
