/* Area r4g, group 15: coloured screen fade (0x001A4FB0). Names inferred. */
#include <stdint.h>

extern void    *r4g_fadeQuad40AE18;              /* 0x0040AE18 four-vertex quad */
extern uint32_t a1a_g1E2148;                     /* 0x001E2148 */
extern int32_t  a1a_g1E24C0;                     /* 0x001E24C0 */
extern int32_t  aac_g1E2440;                     /* 0x001E2440 */
extern int32_t  r4d_g1E2450;                     /* 0x001E2450 */
extern int32_t  aac_g1E243C;                     /* 0x001E243C */
extern int32_t  r4f_rs1E2478;                    /* 0x001E2478 */
extern int32_t  r4f_rs1E2448;                    /* 0x001E2448 */
extern int32_t  r4f_rs1E244C;                    /* 0x001E244C */
extern int32_t  r4f_rs1E247C;                    /* 0x001E247C */
extern int32_t  r4f_tss1E2150;                   /* 0x001E2150 */
extern int32_t  r4f_tss1E2154;                   /* 0x001E2154 */
extern int32_t  r4f_tss1E21D0;                   /* 0x001E21D0 */
extern int32_t  r4f_tss1E21D4;                   /* 0x001E21D4 */
void  sub_001A5300(void);
void  r4g_QuadTint1A4190(void *quad, float r, float g, float b, float a);   /* regargs: quad=EAX r=XMM0 */
void  __fastcall sub_001D4350(int reg, int v);
void  sub_001A1D50(int v);
void  r4c_TargetSelect(int v);
void  __stdcall sub_001D55A0(int v);
void  __stdcall sub_001D4720(int v);
int   r4e_WrapBackBuffer(void);
int   r4e_WrapDepthBuffer(void);
void  __stdcall r4f_SetTexture1D3AB0(int stage, int tex);
void  __stdcall sub_001D5AC0(int type, int count, const void *data, int stride);
void  sub_001A52F0(void);

/* 0x001A4FB0: draw a full-screen fade of colour c (0-255 RGB, alpha 0-128) unless its
   alpha is zero: tint the quad, switch off depth and culling, pick the fade target, blend
   it over the back and depth buffers bound as textures, draw it, unbind them and restore
   the default states. */
void r4g_ColourFade1A4FB0(const float *c)
{
    if (c[3] == 0.0f)
        return;
    sub_001A5300();
    r4g_QuadTint1A4190(r4g_fadeQuad40AE18, c[0] * 0.00392156886f, c[1] * 0.00392156886f, c[2] * 0.00392156886f, (float)(c[3] * 0.0078125));
    sub_001D4350(0x40300, 0);
    aac_g1E2440 = 0;
    a1a_g1E2148 |= 0x2000;
    a1a_g1E24C0 = 0;
    sub_001D4720(0);
    sub_001A1D50(7);
    r4c_TargetSelect(9);
    sub_001D55A0(0);
    sub_001D4350(0x4035c, 0);
    r4d_g1E2450 = 0;
    sub_001D4350(0x40304, 1);
    aac_g1E243C = 1;
    sub_001D4350(0x40350, 0x8006);
    r4f_rs1E2478 = 0x8006;
    sub_001D4350(0x40344, 0x302);
    r4f_rs1E2448 = 0x302;
    sub_001D4350(0x40348, 1);
    r4f_rs1E244C = 1;
    sub_001D4350(0x40350, 0x8006);
    r4f_rs1E2478 = 0x8006;
    sub_001D4350(0x40344, 0x302);
    r4f_rs1E2448 = 0x302;
    sub_001D4350(0x40348, 0x303);
    r4f_rs1E244C = 0x303;
    r4f_SetTexture1D3AB0(0, r4e_WrapBackBuffer());
    r4f_SetTexture1D3AB0(1, r4e_WrapDepthBuffer());
    r4f_tss1E2150 = 3;
    r4f_tss1E2154 = 3;
    r4f_tss1E21D0 = 3;
    a1a_g1E2148 |= 3;
    r4f_tss1E21D4 = 3;
    sub_001D5AC0(6, 4, r4g_fadeQuad40AE18, 0x30);
    r4f_SetTexture1D3AB0(1, 0);
    r4f_SetTexture1D3AB0(0, 0);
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
    sub_001D4350(0x4034c, 0);
    r4f_rs1E247C = 0;
    sub_001A52F0();
}
