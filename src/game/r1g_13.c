/* Area r1g, file 13: close the vertex batch into DMA chunks (0x0003A2A0). Names inferred. */
#include "r1g.h"

void sub_00102FA0(const char *file, int line);   /* debug check (no-op in release) */
extern const char r1g_srcFile266D78[];            /* 0x00266D78 */

/* GIF tag (two 64-bit words); same layout as R4GifTag in r4_15.c. */
typedef struct R1gGifTag13 {
    union {
        uint64_t q;
        struct {
            uint64_t nloop : 15;
            uint64_t eop   : 1;
            uint64_t pad16 : 30;
            uint64_t pre   : 1;
            uint64_t prim  : 11;
            uint64_t flg   : 2;
            uint64_t nreg  : 4;
        } f;
    } tag;
    uint64_t regs;
} R1gGifTag13;

/* Fill a one-register GIF tag in place (every field store kept). */
#define R1G_TAG(t, n, pr)              \
    do {                               \
        (t)->tag.q = (n) & 0x7FFF;     \
        (t)->tag.f.eop = 1;            \
        (t)->tag.f.pre = 1;            \
        (t)->tag.f.prim = (pr);        \
        (t)->tag.f.flg = 0;            \
        (t)->tag.f.nreg = 1;           \
        (t)->regs = 4;                 \
    } while (0)

/* 0x3A2A0: close the current vertex batch: point the head tag at the chain
   that starts at the write pointer, then cut the vertices into chunks the VU
   buffer takes (0x8C rounded down to a multiple of r1g_batchA3DCFE4),
   overlapping r1g_batchB3DCFE8 vertices: per chunk a CNT tag, two GIF tags
   (batch primitive, then with bits 0-2 replaced by r1g_batchC3DCF08), a REF
   tag to the vertex data and an END tag. Returns the chain end. */
uint32_t *r1g_BatchClose03A2A0(void)
{
    uint32_t n = ((uint32_t)r1g_batchCur3DCEFC - (uint32_t)r1g_batchStart3DCEF8) >> 4;
    uint32_t *q;
    uint32_t base, chunk, prim, primB, m;
    int32_t left;

    if (n != (uint32_t)r1g_batchCount3DCF00) {
        sub_00102FA0(r1g_srcFile266D78, 0xF2);
        if (n != (uint32_t)r1g_batchCount3DCF00)
            for (;;) ;
    }
    q = (uint32_t *)r1g_batchCur3DCEFC;
    ((uint32_t *)r1g_batchHead3DCEF0)[0] = 0x20000000;
    ((uint32_t *)r1g_batchHead3DCEF0)[1] = (uint32_t)q & 0xFFFFFFF;
    ((uint32_t *)r1g_batchHead3DCEF0)[2] = 0;
    ((uint32_t *)r1g_batchHead3DCEF0)[3] = 0;
    base = (uint32_t)r1g_batchStart3DCEF8;
    chunk = 0x8C - 0x8C % (uint32_t)r1g_batchA3DCFE4;
    q[0] = 0x10000001;
    q[1] = 0;
    q[3] = 0x6C010018;
    q[2] = 0x1000101;
    q[4] = 0x8E;
    q[5] = 0;
    q[6] = 0;
    q[7] = 0;
    q += 8;
    prim = r1g_batchFlags3DCF04;
    primB = prim & ~7u;
    left = r1g_batchCount3DCF00;
    do {
        q[0] = 0x10000000;
        q[1] = 0;
        q[2] = 0;
        q[3] = 0x11000000;
        q[6] = 0x1000101;
        q[4] = 0x10000002;
        q[5] = 0;
        q[7] = 0x6C028000;
        m = (uint32_t)left > chunk ? chunk : (uint32_t)left;
        q += 4;
        R1G_TAG((volatile R1gGifTag13 *)(q + 4), m, prim);
        R1G_TAG((volatile R1gGifTag13 *)(q + 8), m, primB | r1g_batchC3DCF08);
        q += 12;
        q[1] = base & 0xFFFFFFF;
        q[0] = m | 0x30000000;
        q[3] = (m << 16) | 0x6C008002;
        q += 4;
        q[-2] = 0x1000101;
        q[0] = 0x10000000;
        q[1] = 0;
        q[2] = 0;
        q[3] = 0x17000000;
        base += (m - r1g_batchB3DCFE8) * 16;
        left += r1g_batchB3DCFE8 - m;
        q += 4;
    } while (left > r1g_batchB3DCFE8);
    return q;
}
