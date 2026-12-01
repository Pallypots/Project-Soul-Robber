/* Area r4g, group 17: draw a textured screen rectangle (0x001A5990). Names inferred. */
#include <stdint.h>
#include "oogie.h"

/* Screen rectangle (same layout as R4gBlitRect in r4g_16.c). */
typedef struct R4gRectIn {
    float    color00[3];      /* +0x00 */
    float    alpha0C;         /* +0x0C */
    float    dst10[2];        /* +0x10 */
    float    src18[2];        /* +0x18 */
    float    dstEnd20[2];     /* +0x20 */
    float    srcEnd28[2];     /* +0x28 */
    float    z30;             /* +0x30 */
} R4gRectIn;

typedef struct R4gRectVtx { float x, y, z, rhw; uint32_t color; float u, v; } R4gRectVtx;   /* 0x1C */
typedef struct R4gSurfDesc { uint8_t unk00[0x0C]; int32_t height0C; int32_t width10; } R4gSurfDesc;
typedef struct R4gTarget { uint8_t unk00[0x14]; R4gSurfDesc *desc14; } R4gTarget;

extern R4gTarget *r4j_curTex40B0E8;              /* 0x0040B0E8 */
extern void      *a1a_renderLock;                /* 0x0040B0E0 */
extern float      r4e_depth40AE88[4];            /* 0x0040AE88 */
extern uint32_t   a1a_g1E2148;                   /* 0x001E2148 */
extern int32_t    a1a_g1E24C0;                   /* 0x001E24C0 */
extern int32_t    r4f_rs1E2498;                  /* 0x001E2498 */
extern int32_t    r4f_g1E24E8;                   /* 0x001E24E8 */
void  sub_001A1D50(int v);
void  r4c_TargetSelect(int v);
void  __fastcall r4f_SetVSConsts1D2490(int reg, const float *v);
void  __fastcall sub_001D4350(int reg, int v);
void  __stdcall sub_001D4720(int v);
void  __stdcall sub_001D5AC0(int type, int count, const void *data, int stride);

/* 0x001A5990: draw rectangle r as a pre-transformed quad on the current texture target:
   corners from the destination pair, texture coordinates from the source pair in 1/16
   texels over the target size, one packed colour, depth r->z30. Done under the render
   lock with the rectangle target, depth constants and blend state. Returns 0. */
int r4g_BlitRect1A5990(const R4gRectIn *r)
{
    R4gRectVtx v[4];
    R4gSurfDesc *d;
    volatile uint32_t c;
    int w;
    int h;
    if (!r4j_curTex40B0E8 || !(d = r4j_curTex40B0E8->desc14))
        return 0;
    w = d->width10;
    h = d->height0C;
    v[0].x = r->dst10[0];
    v[1].x = r->dstEnd20[0];
    v[2].x = r->dst10[0];
    v[3].x = r->dstEnd20[0];
    v[0].y = r->dst10[1];
    v[1].y = r->dst10[1];
    v[2].y = r->dstEnd20[1];
    v[3].y = r->dstEnd20[1];
    v[0].rhw = 1.0f;
    v[1].rhw = 1.0f;
    v[2].rhw = 1.0f;
    v[3].rhw = 1.0f;
    v[0].z = r->z30;
    v[1].z = r->z30;
    v[2].z = r->z30;
    v[3].z = r->z30;
    c = (int)r->color00[1] << 9;
    c |= (int)r->alpha0C << 24;
    c |= (int)r->color00[2] << 1;
    c |= (int)r->color00[0] << 17;
    v[0].u = r->src18[0] * 0.0625f / (float)w;
    v[2].u = v[0].u;
    v[0].color = c;
    v[1].color = c;
    v[2].color = c;
    v[3].color = c;
    v[0].v = r->src18[1] * 0.0625f / (float)h;
    v[1].u = r->srcEnd28[0] * 0.0625f / (float)w;
    v[1].v = v[0].v;
    v[2].v = r->srcEnd28[1] * 0.0625f / (float)h;
    v[3].u = v[1].u;
    v[3].v = v[2].v;
    RtlEnterCriticalSection(a1a_renderLock);
    sub_001A1D50(2);
    r4c_TargetSelect(0xc);
    r4f_SetVSConsts1D2490(0xc, r4e_depth40AE88);
    a1a_g1E2148 |= 0x2000;
    a1a_g1E24C0 = 0;
    sub_001D4350(0x41d78, 0x10);
    r4f_rs1E2498 = 0x10;
    sub_001D4720(0);
    a1a_g1E2148 |= 0x1200;
    r4f_g1E24E8 = 0;
    sub_001D5AC0(6, 4, v, 0x1c);
    RtlLeaveCriticalSection(a1a_renderLock);
    return 0;
}
