/* Area r4b, file 24: overlay quad draw (0x001BC320). Names inferred.
   Sets the texture-stage and render state for a full-colour overlay, binds
   up to four textures of the overlay's current frame, picks a pixel shader
   (blended when a fourth texture is bound or the overlay is not opaque),
   and draws one textured rectangle as a 4-vertex strip. */
#include <stdint.h>

typedef struct R4bTss24 {                 /* cached texture-stage state, 0x80 bytes per stage */
    uint32_t addrU, addrV, addrW;          /* +0x00 */
    uint32_t magFilter, minFilter;         /* +0x0C */
    uint8_t  _14[0x38 - 0x14];
    uint32_t colorOp;                      /* +0x38 */
    uint32_t colorArg0;                    /* +0x3C */
    uint32_t alphaOp;                      /* +0x40 */
    uint32_t _44;
    uint32_t alphaArg;                     /* +0x48 */
    uint8_t  _4c[0x80 - 0x4C];
} R4bTss24;

typedef struct R4bFrame24 { int32_t tex[4]; uint8_t _10[0x10]; } R4bFrame24;   /* 0x20 bytes */
typedef struct R4bOverlay24 {
    R4bFrame24 frame[2];
    int32_t    _40;
    uint32_t   u0, v0, u1, v1;              /* +0x44 texel rectangle */
    int32_t    cur;                         /* +0x54 current frame */
} R4bOverlay24;

typedef struct R4bVtx24 { float x, y, z, rhw; uint32_t col; float u0, v0, u1, v1; } R4bVtx24;

extern uint32_t r4b_tssDirty1E2148;
extern R4bTss24 r4b_tss1E2150[4];
extern int32_t  r4b_g1E2450, r4b_alphaOn1E243C, r4b_srcBlend1E2448, r4b_dstBlend1E244C;
extern uint8_t  r4b_psBlend27BB18[], r4b_psOpaque27BA28[];
void __stdcall  r4b_TexStage1D4BC0(int stage, int on);
void __stdcall  r4f_SetTexture1D3AB0(int stage, int tex);
void __stdcall  sub_001D55A0(int v);
void __fastcall sub_001D4350(int reg, int v);
void __stdcall  sub_001D4720(int v);
void __stdcall  sub_001D2AC0(int fvf);
void __stdcall  r4b_SetShader1D1BD0(const void *ps);
void __stdcall  sub_001D5AC0(int type, int count, const void *data, int stride);

static __forceinline float r4b_U2F24(uint32_t x)
{
    volatile uint32_t v;
    v = x;
    return (float)v;
}

void r4b_OverlayQuad1BC320(int unused, R4bOverlay24 *o, uint32_t w, uint32_t h,
                           float x, float y, float sx, float sy, float a)
{
    R4bVtx24 v[4];
    R4bFrame24 *f;
    int i;

    r4b_tssDirty1E2148 |= 0xF;
    for (i = 0; i < 4; i++) {
        r4b_tss1E2150[i].magFilter = 2;
        r4b_tss1E2150[i].minFilter = 2;
        r4b_tss1E2150[i].addrU = 3;
        r4b_tss1E2150[i].addrV = 3;
        r4b_tss1E2150[i].addrW = 3;
    }
    r4b_TexStage1D4BC0(0, 0);
    r4b_TexStage1D4BC0(1, 1);
    r4b_TexStage1D4BC0(2, 1);
    r4f_SetTexture1D3AB0(0, o->frame[o->cur].tex[0]);
    r4f_SetTexture1D3AB0(1, o->frame[o->cur].tex[1]);
    r4f_SetTexture1D3AB0(2, o->frame[o->cur].tex[2]);
    sub_001D55A0(0);
    sub_001D4350(0x4035C, 0);
    r4b_g1E2450 = 0;
    sub_001D4720(0);
    sub_001D2AC0(0x244);
    if (o->frame[o->cur].tex[3]) {
        r4b_TexStage1D4BC0(3, 0);
        r4f_SetTexture1D3AB0(3, o->frame[o->cur].tex[3]);
        r4b_SetShader1D1BD0(r4b_psBlend27BB18);
    } else {
        r4b_SetShader1D1BD0(r4b_psOpaque27BA28);
        if (a >= 0.9999f) {
            sub_001D4350(0x40304, 0);
            r4b_alphaOn1E243C = 0;
            r4b_tss1E2150[0].alphaOp = 2;
            goto draw;
        }
    }
    sub_001D4350(0x40304, 1);
    r4b_alphaOn1E243C = 1;
    sub_001D4350(0x40344, 0x302);
    r4b_srcBlend1E2448 = 0x302;
    sub_001D4350(0x40348, 0x303);
    r4b_dstBlend1E244C = 0x303;
    r4b_tss1E2150[0].alphaOp = 4;
    r4b_tss1E2150[0].colorArg0 = 0;
draw:
    r4b_tss1E2150[0].colorOp = 2;
    r4b_tssDirty1E2148 |= 0x800;
    r4b_tss1E2150[0].alphaArg = 2;
    v[0].x = x;
    v[0].y = y;
    v[0].z = 0.0f;
    v[0].rhw = 0.0f;
    v[0].col = 0xFFFFFF - ((uint32_t)(int)(__int64)(a * -255.0f) << 24);
    v[0].u0 = -0.5f;
    v[0].v0 = -0.5f;
    v[0].u1 = -0.5f;
    v[0].v1 = -0.5f;
    v[1] = v[0];
    v[1].x = r4b_U2F24(w) * sx + x;
    v[1].u0 = r4b_U2F24(o->u0) - 0.5f;
    v[1].u1 = r4b_U2F24(o->u1) - 0.5f;
    v[2] = v[0];
    v[2].y = r4b_U2F24(h) * sy + y;
    v[2].v0 = r4b_U2F24(o->v0) - 0.5f;
    v[2].v1 = r4b_U2F24(o->v1) - 0.5f;
    v[3] = v[1];
    v[3].v0 = v[2].v0;
    v[3].v1 = v[2].v1;
    v[3].y = v[2].y;
    sub_001D5AC0(6, 4, v, sizeof(R4bVtx24));
}
