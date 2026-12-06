/* Area m1, file 513: hint-mark debug overlay. Names inferred. */
#include <stdint.h>
#include <xmmintrin.h>

typedef struct M1HintEnt513 { uint8_t unk00[4]; float f4; uint8_t unk08[4]; void *att0C; } M1HintEnt513;
typedef struct M1HintNode513 { struct M1HintNode513 *next; uint8_t unk04[8]; M1HintEnt513 *ent0C; } M1HintNode513;
typedef struct M1Scene513 { uint8_t unk00[0x44]; void *slots44; } M1Scene513;

extern uint8_t        m1_dbgFlags42CE3C;   /* 0x0042CE3C */
extern M1Scene513    *m1_scene42C8E4;      /* 0x0042C8E4 */
extern M1HintNode513 *m1_hintList3DDC64;   /* 0x003DDC64 */

uint8_t *sub_000847F0(void *a, int b);
void     sub_001AD940(float *m);
void     sub_000F5D40(float *dst, const float *src);
void     sub_001AE140(int32_t *out, const void *m, const float *p, int z);
void     sub_001AD9B0(float *dst, const void *m, const float *v);
int      m1_AttachPos03AAF0(M1HintEnt513 *e, float *out);
uint32_t *m1_DebugAxesS03A9A0(uint32_t color, uint32_t *p, const float *m, float s);
extern const char m1_fmt266DD4[];   /* 0x00266DD4 "[%d]:%7.3f" */
int      m1_DrawTextf2E8C0(int a1, int a2, int a3, int a4, int a5, int a6, const char *fmt, ...);

/* 0x3AD10: with debug flag 0x40 set, draw axes at every hint mark with an attachment
   and, when it is inside the view volume, its index and value as text. */
uint32_t *m1_HintMarkDebug3AD10(uint32_t *p)
{
    M1HintNode513 *n;
    M1HintEnt513 *e;
    uint8_t *sl;
    int i;
    float pos[4];
    float v[4];
    int32_t s[4];
    int volatile sx, sy;
    float m[16];
    if (!(m1_dbgFlags42CE3C & 0x40)) return p;
    sl = sub_000847F0(m1_scene42C8E4->slots44, 2);
    sub_001AD940(m);
    i = 0;
    for (n = m1_hintList3DDC64; n != 0; n = n->next, i++) {
        e = n->ent0C;
        if (e->att0C == 0 || m1_AttachPos03AAF0(e, pos) != 0) continue;
        sub_000F5D40(m + 12, pos);
        p = m1_DebugAxesS03A9A0(0x80202080, p, m, 2.0f);
        sub_001AE140(s, sl + 0x1F0, pos, 0);
        sub_001AD9B0(v, sl + 0x230, pos);
        if (v[3] < 0.0f) v[3] = 0.0f - v[3];
        if (-v[3] > v[0] || v[0] > v[3] || -v[3] > v[1] || v[1] > v[3]
            || -v[3] > v[2] || v[2] > v[3]) continue;
        sx = ((s[0] - 0x8000) >> 4) + 0x100;
        sy = ((s[1] - 0x8000) >> 4) * 2 + 0xE0;
        p = (uint32_t *)m1_DrawTextf2E8C0((int)p, sx + 0x10, sy + 0x10, 0x80808080, 0, 0,
                m1_fmt266DD4, i, (double)e->f4);
    }
    return p;
}
