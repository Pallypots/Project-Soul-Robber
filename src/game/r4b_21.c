/* Area r4b, file 21: render-target texture setup (0x001BA170). Names inferred. */
#include "r4b.h"

typedef struct R4bFrame21 {
    uint8_t  unk00[0x0C];
    int32_t  w0C;               /* +0x0C frame width */
    int32_t  h10;               /* +0x10 frame height */
    uint8_t  psm14;             /* +0x14 pixel format */
} R4bFrame21;
/* Render-target texture header (0x80 bytes; the layout R4bTexHdr17 reads). */
typedef struct R4bRtHdr21 {
    uint32_t magic00;           /* +0x00 'P2IG' */
    uint16_t size04;            /* +0x04 */
    uint8_t  unk06[6];
    uint16_t flags0C;           /* +0x0C */
    uint16_t levels0E;          /* +0x0E */
    int32_t  unk10, unk14;      /* +0x10 */
    int64_t  id18;              /* +0x18 */
    uint16_t logW20, logH22;    /* +0x20 */
    uint8_t  psm24, cpsm25;     /* +0x24 */
    uint8_t  unk26[2];
    uint32_t base28;            /* +0x28 */
    uint8_t  unk2C[0x80 - 0x2C];
} R4bRtHdr21;

extern R4bRtHdr21 r4b_rtHdr40F550[4];
R4bFrame21 *sub_001BB230(void);
void r4b_TexAlloc1B9CF0(R4bRtHdr21 *h, R4bTexEnt *e);   /* regargs: h=EAX e=ESI */

/* Smallest k with 2^k >= n (0 for n < 1). */
static __forceinline int r4b_Log2_21(int n)
{
    int k;
    if (n < 1)
        return 0;
    k = 1;
    for (n--; n > 1; n /= 2)
        k++;
    return k;
}

/* 64-bit field writes on a texture register, one store per field. */
#define R4B_Q(e)          (*(volatile uint64_t *)((e)->v28))
#define R4B_SET(e, m, v)  (R4B_Q(e) = (R4B_Q(e) & ~(uint64_t)(m)) | (v))

/* 0x1BA170: describe the four render targets (two double-buffered pairs)
   as textures of the current frame size: headers, GS memory, the CLAMP
   register (wrap to the frame size), then each TEX0 register: base 0 or
   past the first target, width in 64-pixel units, log2 sizes, and the
   colour component on for the first pair. */
void r4b_RtInit1BA170(void)
{
    R4bFrame21 *fr = sub_001BB230();
    R4bRtHdr21 *h;
    R4bTexEnt *e;
    int i;
    uint8_t *volatile wp;
    uint32_t volatile lw;     /* log size kept for the colour-component mask */

    i = 0;
    wp = (uint8_t *)r4b_rtHdr40F550 + 4;   /* walk biased by 4 like the original */
    do {
        uint8_t *w0 = wp;
        h = (R4bRtHdr21 *)(w0 - 4);
        h->id18 = -1 - (int64_t)i;
        h->magic00 = 0x47493250;
        h->size04 = 0x60;
        h->flags0C = 1;
        h->levels0E = 0;
        h->unk10 = -1;
        h->unk14 = -1;
        h->logW20 = (uint16_t)r4b_Log2_21(fr->w0C);
        h->logH22 = (uint16_t)r4b_Log2_21(fr->h10);
        h->psm24 = fr->psm14;
        h->cpsm25 = 0;
        i++;
        wp = w0 + sizeof(R4bRtHdr21);
    } while ((intptr_t)wp < (intptr_t)((uint8_t *)r4b_rtHdr40F550 + 4 + sizeof r4b_rtHdr40F550));
    r4b_rtHdr40F550[0].base28 = 0;
    r4b_rtHdr40F550[1].base28 = (uint32_t)(fr->h10 * fr->w0C) >> 6;
    r4b_rtHdr40F550[2].base28 = 0;
    r4b_rtHdr40F550[3].base28 = (uint32_t)(fr->h10 * fr->w0C) >> 6;
    for (e = r4b_g40F398, h = r4b_rtHdr40F550; (intptr_t)h < (intptr_t)(r4b_rtHdr40F550 + 4); h++, e++) {
        sub_001B9460(e, h);
        r4b_TexAlloc1B9CF0(h, e);
        *(uint64_t *)(e->v40 + 8) =
            (((uint64_t)(uint32_t)(fr->h10 - 1) << 20 | (uint32_t)(fr->w0C - 1)) << 14) | 0xA;
    }

    e = &r4b_g40F398[0];
    R4B_SET(e, 0x3FFF, 0);
    R4B_SET(e, 0xFC000, (uint64_t)((uint32_t)fr->w0C >> 6 & 0x3F) << 14);
    R4B_SET(e, 0x3C000000, (uint64_t)(r4b_Log2_21(fr->w0C) & 0xF) << 26);
    R4B_SET(e, 0x3C0000000ull, (uint64_t)((r4b_Log2_21(fr->h10) & 0xF) | 0x10) << 30);

    e = &r4b_g40F398[1];
    R4B_SET(e, 0x3FFF, (uint32_t)(fr->h10 * fr->w0C) >> 6 & 0x3FFF);
    R4B_SET(e, 0xFC000, (uint64_t)((uint32_t)fr->w0C >> 6 & 0x3F) << 14);
    R4B_SET(e, 0x3C000000, (uint64_t)(r4b_Log2_21(fr->w0C) & 0xF) << 26);
    R4B_SET(e, 0x3C0000000ull, (uint64_t)((r4b_Log2_21(fr->h10) & 0xF) | 0x10) << 30);

    e = &r4b_g40F448[0];
    R4B_SET(e, 0x3FFF, 0);
    R4B_SET(e, 0xFC000, (uint64_t)((uint32_t)fr->w0C >> 6 & 0x3F) << 14);
    R4B_SET(e, 0x3C000000, (uint64_t)(r4b_Log2_21(fr->w0C) & 0xF) << 26);
    lw = r4b_Log2_21(fr->h10) & 0xF;
    R4B_SET(e, 0x7C0000000ull, (uint64_t)(lw & ~0x10u) << 30);

    e = &r4b_g40F448[1];
    R4B_SET(e, 0x3FFF, (uint32_t)(fr->h10 * fr->w0C) >> 6 & 0x3FFF);
    R4B_SET(e, 0xFC000, (uint64_t)((uint32_t)fr->w0C >> 6 & 0x3F) << 14);
    R4B_SET(e, 0x3C000000, (uint64_t)(r4b_Log2_21(fr->w0C) & 0xF) << 26);
    lw = r4b_Log2_21(fr->h10) & 0xF;
    R4B_SET(e, 0x7C0000000ull, (uint64_t)(lw & ~0x10u) << 30);
}
