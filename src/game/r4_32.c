/* Area r4, file 32: ribbon trail packet builder (0x001BA990). Names inferred. */
#include <stdint.h>

/* One trail strand: a 60-slot ring of positions plus the bone it follows. */
typedef struct R4TrailNode32 {
    float    ring[60][4];   /* +0x000 */
    uint8_t *bone3C0;       /* +0x3C0 position at +0x70 */
} R4TrailNode32;
typedef struct R4Trail32 {
    uint8_t  unk000[0xB0];
    float    colB0[4];      /* +0x0B0 */
    uint32_t flagsC0;       /* +0x0C0 bit 0 = finished */
    int32_t  modeC4;        /* +0x0C4 0 grow, 1 run, 2 shrink */
    int32_t  uvModeC8;      /* +0x0C8 */
    uint8_t  unk0CC[4];
    int32_t  strandsD0;     /* +0x0D0 */
    R4TrailNode32 *nodesD4; /* +0x0D4 */
    int32_t  headD8;        /* +0x0D8 ring head 0..59 */
    uint8_t  unk0DC[4];
    uint32_t texE0, texE4;  /* +0x0E0 texture register */
    int32_t  texE8;         /* +0x0E8 */
    float    vStepEC;       /* +0x0EC */
    int32_t  maxLenF0;      /* +0x0F0 */
    int32_t  lenF4;         /* +0x0F4 */
    float    vScrollF8;     /* +0x0F8 */
} R4Trail32;
typedef struct R4TexInfo32 { uint8_t unk00[0x18]; uint32_t w18, h1C; int32_t fmt20; } R4TexInfo32;

extern uint8_t *r4_g40F334;
extern uint8_t  r4j_renderFlags412F30;
void         sub_000F5D40(void *dst, const void *src);
R4TexInfo32 *sub_001BB230(void);
uint32_t     sub_001BB240(int fmt, uint32_t w, uint32_t h);
void         r4e_SetRenderState4035C(int on);
uint32_t    *r4b_TexBindCmd(uint32_t *cmd, int idx);
void         sub_001A69C0(uint32_t lo, uint32_t hi);
void         r4f_MatCopy1ADA40(float *dst, const void *src);
int          r4e_DrawPrimsUP(const void *verts, int count);

/* Wrap a ring index into 0..59. */
static __inline int r4_Wrap60_32(int k)
{
    if (k >= 60)
        k += (int)((uint32_t)k / 60u) * -60;
    if (k < 0)
        k += (int)((uint32_t)(-1 - k) / 60u) * 60 + 60;
    return k;
}

/* 0x1BA990: unless finished, record each strand's bone position at the ring
   head, then emit GS packets: texture setup, then per trail segment j one strip
   of strandsD0 vertex pairs (current and previous ring slot) with alpha fading
   from 128 by j, colour colB0 clamped to 255; restore the texture and advance
   the trail state (grow/run/shrink, ring head, v scroll). Returns the new end. */
uint32_t *r4_TrailDraw1BA990(uint32_t *pkt, R4Trail32 *o)
{
    float col[4], m[16];
    float step, u, v;
    R4TrailNode32 *nd;
    R4TexInfo32 *tex;
    uint32_t *p, *q, w;
    uint32_t *volatile vp;     /* keeps the mid-pair pointer bump (precedent r4_14) */
    int i, j, jj, cur, prev, a;

    if (o->flagsC0 & 1)
        return pkt;
    nd = o->nodesD4;
    if (o->modeC4 != 2)
        for (i = 0; i < o->strandsD0; i++, nd++)
            sub_000F5D40(nd->ring[o->headD8], nd->bone3C0 + 0x70);

    tex = sub_001BB230();
    p = pkt;
    p[0] = 0x10000002; p[1] = 0; p[2] = 0; p[3] = 0x50000002; p += 4;
    p[0] = 0x8001; p[1] = 0x10004000; p[2] = 0xE; p[3] = 0; p += 4;
    w = sub_001BB240(tex->fmt20, tex->w18, tex->h1C);
    *(uint64_t *)p = (uint64_t)w | ((uint64_t)(uint32_t)(tex->fmt20 | 0x100) << 24);
    p[2] = 0x4E; p[3] = 0; p += 4;
    r4e_SetRenderState4035C(0);
    p[0] = 0x10000000; p[1] = 0; p[2] = 0; p[3] = 0x11000000;
    p = r4b_TexBindCmd(p + 4, o->texE8);
    p[0] = 0x10000002; p[1] = 0; p[2] = 0; p[3] = 0x50000002;
    p[4] = 0x8001; p[5] = 0x10004000; p[6] = 0xE; p[7] = 0;
    p += 8;
    p[0] = o->texE0; p[1] = o->texE4; p[2] = 0x42; p[3] = 0; p += 4;
    sub_001A69C0(o->texE0, o->texE4);

    sub_000F5D40(col, o->colB0);
    if (col[0] > 255.0f) col[0] = 255.0f;
    if (col[1] > 255.0f) col[1] = 255.0f;
    if (col[2] > 255.0f) col[2] = 255.0f;
    r4f_MatCopy1ADA40(m, r4_g40F334 + 0x1F0);
    step = 1.0f / (float)(o->strandsD0 - 1);
    cur = o->headD8;
    prev = r4_Wrap60_32(cur - 1);
    for (j = 0; j < o->lenF4; j++) {
        p[1] = 0; p[2] = 0;
        p[0] = (o->strandsD0 * 6 + 2) | 0x10000000;
        p[3] = (o->strandsD0 * 6 + 2) | 0x50000000;
        p += 4;
        p[0] = 0x10000000; p[1] = 0; p[2] = 0; p[3] = 0x11000000;
        p += 4;
        p[2] = 0x421421; p[3] = 0;
        *(int64_t *)p = (int64_t)o->strandsD0 | 0x602E400000008000LL;
        p += 4;
        u = 0.0f;
        switch (o->uvModeC8) {
        case 0:
            v = (float)j * o->vStepEC;
            break;
        case 1:
            v = (float)j * o->vStepEC + o->vScrollF8;
            break;
        }
        if (v > 1.0f)
            v -= 1.0f;
        q = p;
        {
            int32_t volatile vj = j;   /* j * 128 per segment, not a running sum */
            jj = vj << 7;
        }
        for (i = 0; i < o->strandsD0; i++) {
            sub_000F5D40(p, o->nodesD4[i].ring[cur]);
            a = 0x80 - jj / o->lenF4;
            col[3] = (float)a;
            sub_000F5D40(p + 4, col);
            ((float *)p)[8] = u;
            ((float *)p)[9] = v;
            ((float *)p)[10] = 1.0f;
            ((float *)p)[11] = 1.0f;
            vp = p + 12;
            p = vp;
            sub_000F5D40(p, o->nodesD4[i].ring[prev]);
            a = 0x80 - jj / o->lenF4;
            col[3] = (float)a;
            sub_000F5D40(p + 4, col);
            ((float *)p)[8] = u;
            ((float *)p)[9] = v + o->vStepEC;
            ((float *)p)[10] = 1.0f;
            ((float *)p)[11] = 1.0f;
            p += 12;
            u += step;
        }
        r4e_DrawPrimsUP(q, o->strandsD0);
        cur = r4_Wrap60_32(cur - 1);
        prev = r4_Wrap60_32(prev - 1);
    }

    p[0] = 0x10000002; p[1] = 0; p[2] = 0; p[3] = 0x50000002; p += 4;
    p[0] = 0x8001; p[1] = 0x10004000; p[2] = 0xE; p[3] = 0; p += 4;
    w = sub_001BB240(tex->fmt20, tex->w18, tex->h1C);
    *(uint64_t *)p = (uint64_t)w | ((uint64_t)(uint32_t)tex->fmt20 << 24);
    p[2] = 0x4E; p[3] = 0; p += 4;
    r4e_SetRenderState4035C(1);
    if (r4j_renderFlags412F30 & 1)
        return p;
    switch (o->modeC4) {
    case 2:
        if (o->lenF4 > 0) {
            o->lenF4--;
            return p;
        }
        o->flagsC0 |= 1;
        return p;
    case 0:
        if (o->lenF4 < o->maxLenF0)
            o->lenF4++;
        else
            o->modeC4 = 1;
        /* fall through */
    case 1:
        o->headD8 = r4_Wrap60_32(o->headD8 + 1);
        o->vScrollF8 -= o->vStepEC;
        if (0.0f > o->vScrollF8)
            o->vScrollF8 += 1.0f;
        break;
    }
    return p;
}
