/* Area r4g, group 14: screen overlay quad draw (0x001A4D70). Names inferred. */
#include <stdint.h>

/* Screen overlay record (0x1C bytes) in the table at 0x0040AE1C. */
typedef struct R4gOverlay {
    int32_t  tex00[4];        /* +0x00 texture per frame */
    void    *quad10;          /* +0x10 four-vertex quad (0x30 stride) */
    int32_t  unk14;           /* +0x14 */
    int32_t  frame18;         /* +0x18 */
} R4gOverlay;
typedef struct R4gFadeState { uint8_t unk00[0x0C]; uint32_t alpha0C; } R4gFadeState;

extern R4gOverlay r4g_overlays40AE1C[];          /* 0x0040AE1C */
extern uint32_t   a1a_g1E2148;                   /* 0x001E2148 */
extern int32_t    a1a_g1E24C0;                   /* 0x001E24C0 */
extern int32_t    aac_g1E2440;                   /* 0x001E2440 */
extern int32_t    r4d_g1E2450;                   /* 0x001E2450 */
extern int32_t    aac_g1E243C;                   /* 0x001E243C */
extern int32_t    r4f_rs1E2478;                  /* 0x001E2478 */
extern int32_t    r4f_rs1E2448;                  /* 0x001E2448 */
extern int32_t    r4f_rs1E244C;                  /* 0x001E244C */
extern int32_t    r4f_tss1E2150;                 /* 0x001E2150 */
extern int32_t    r4f_tss1E2154;                 /* 0x001E2154 */
R4gFadeState *sub_00039810(int i);
void  r4g_QuadTint1A4190(void *quad, float r, float g, float b, float a);   /* regargs: quad=EAX r=XMM0 */
void  __fastcall sub_001D4350(int reg, int v);
void  __fastcall r4g_RenderStateB1D4350(int reg, int v);   /* alias of 0x001D4350 */
void  sub_001A1D50(int v);
void  r4c_TargetSelect(int v);
void  __stdcall sub_001D55A0(int v);
void  __stdcall sub_001D4720(int v);
void  __stdcall r4f_SetTexture1D3AB0(int stage, int tex);
void  __stdcall sub_001D5AC0(int type, int count, const void *data, int stride);

/* 0x001A4D70: draw screen overlay i (0 the fade, others additive): tint its quad by the
   fade alpha (alpha / 128), switch off depth and culling, pick the overlay target, set the
   blend (0 normal source alpha, others additive one/one after a reset), bind the current
   frame's texture, draw the quad, then restore the default blend and depth states. */
void r4g_OverlayDraw1A4D70(int i)
{
    uint32_t a = sub_00039810(i)->alpha0C;
    r4g_QuadTint1A4190(r4g_overlays40AE1C[i].quad10, 1.0f, 1.0f, 1.0f, (float)a * 0.0078125f);
    sub_001D4350(0x40300, 0);
    aac_g1E2440 = 0;
    a1a_g1E2148 |= 0x2000;
    a1a_g1E24C0 = 0;
    sub_001A1D50(2);
    r4c_TargetSelect(9);
    sub_001D55A0(0);
    sub_001D4350(0x4035c, 0);
    r4d_g1E2450 = 0;
    sub_001D4350(0x40304, 1);
    aac_g1E243C = 1;
    sub_001D4720(0);
    if (i == 0) {
        sub_001D4350(0x40350, 0x8006);
        r4f_rs1E2478 = 0x8006;
        sub_001D4350(0x40344, 1);
        r4f_rs1E2448 = 1;
        sub_001D4350(0x40348, 1);
        r4f_rs1E244C = 1;
    } else {
        r4g_RenderStateB1D4350(0x40350, 0x800b);
        r4f_rs1E2478 = 0x800b;
        r4g_RenderStateB1D4350(0x40344, 1);
        r4f_rs1E2448 = 1;
        r4g_RenderStateB1D4350(0x40348, 1);
        r4f_rs1E244C = 1;
        r4g_RenderStateB1D4350(0x40344, 0x302);
        r4f_rs1E2448 = 0x302;
        r4g_RenderStateB1D4350(0x40348, 0x303);
        r4f_rs1E244C = 0x303;
    }
    r4f_tss1E2150 = 3;
    a1a_g1E2148 |= 1;
    r4f_tss1E2154 = 3;
    r4f_SetTexture1D3AB0(0, r4g_overlays40AE1C[i].tex00[r4g_overlays40AE1C[i].frame18]);
    sub_001D5AC0(6, 4, r4g_overlays40AE1C[i].quad10, 0x30);
    sub_001D4350(0x40350, 0x8006);
    r4f_rs1E2478 = 0x8006;
    sub_001D4350(0x40344, 0x302);
    r4f_rs1E2448 = 0x302;
    sub_001D4350(0x40348, 0x303);
    r4f_rs1E244C = 0x303;
    sub_001D55A0(1);
    sub_001D4350(0x40300, 1);
    aac_g1E2440 = 1;
    sub_001D4350(0x4035c, 1);
    r4d_g1E2450 = 1;
}
