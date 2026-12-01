/* Area r4g, group 16: copy a rectangle between two textures (0x001A6620). Names inferred. */
#include <stdint.h>
#include "oogie.h"

typedef struct R4gTexEnt { uint8_t unk00[0x14]; struct R4gTexEnt *base14; uint8_t unk18[0x54 - 0x18]; int32_t tex54; } R4gTexEnt;

/* Screen rectangle handed to 0x001A5990 (0x34 bytes). */
typedef struct R4gBlitRect {
    float    color00[3];      /* +0x00 */
    float    alpha0C;         /* +0x0C */
    float    dst10[2];        /* +0x10 */
    float    src18[2];        /* +0x18 */
    float    dstEnd20[2];     /* +0x20 */
    float    srcEnd28[2];     /* +0x28 */
    float    z30;             /* +0x30 */
} R4gBlitRect;

extern void *a1a_renderLock;                     /* 0x0040B0E0 */
R4gTexEnt *r4f_TexLookup1B9650(int id);
int   __stdcall sub_001D61C0(int tex, int level);
int   __stdcall sub_001D3810(void);
int   __stdcall r4g_GetDepth1D3830(void);
void  __stdcall sub_001D3210(int target, int depth);
void  __stdcall r4f_SetTexture1D3AB0(int stage, int tex);
void  r4g_BlitRect1A5990(R4gBlitRect *r);
void  __stdcall r4e_Release1D5F50(int tex);

/* 0x001A6620: under the render lock, draw texture `from` into texture `to`: the w x h
   rectangle at (sx, sy) of the source lands at (dx, dy) of the target (source texel
   coordinates scaled by 16), with the previous target and depth buffer restored after.
   Nothing is done when the source has a base texture. */
void r4g_TexBlit1A6620(int to, uint32_t dx, uint32_t dy, int from, uint32_t sx, uint32_t sy, uint32_t w, uint32_t h)
{
    R4gBlitRect r;
    R4gTexEnt *a = r4f_TexLookup1B9650(to);
    R4gTexEnt *b = r4f_TexLookup1B9650(from);
    int src = b->tex54;
    int dst = a->tex54;
    int s1;
    int s2;
    int rt;
    int ds;
    volatile uint32_t t;
    if (a->base14->tex54)
        return;
    RtlEnterCriticalSection(a1a_renderLock);
    s1 = sub_001D61C0(src, 0);
    s2 = sub_001D61C0(dst, 0);
    rt = sub_001D3810();
    ds = r4g_GetDepth1D3830();
    sub_001D3210(s2, 0);
    r4f_SetTexture1D3AB0(0, src);
    r.dstEnd20[0] = (float)sx;
    t = sx + w;
    r.srcEnd28[0] = (float)t;
    r.dstEnd20[1] = (float)sy;
    t = sy + h;
    r.srcEnd28[1] = (float)t;
    r.dst10[0] = (float)dx;
    t = dx + w;
    r.src18[0] = (float)t;
    r.dst10[1] = (float)dy;
    t = dy + h;
    r.src18[1] = (float)t;
    r.z30 = 0.0f;
    r.color00[0] = 255.0f;
    r.color00[1] = 255.0f;
    r.color00[2] = 255.0f;
    r.alpha0C = 128.0f;
    r.dstEnd20[0] *= 16.0f;
    r.srcEnd28[0] *= 16.0f;
    r.dstEnd20[1] *= 16.0f;
    r.srcEnd28[1] *= 16.0f;
    r4g_BlitRect1A5990(&r);
    sub_001D3210(rt, ds);
    r4e_Release1D5F50(ds);
    r4e_Release1D5F50(rt);
    r4e_Release1D5F50(s1);
    r4e_Release1D5F50(s2);
    RtlLeaveCriticalSection(a1a_renderLock);
}
