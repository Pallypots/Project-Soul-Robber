/* Area r4g, group 13: skinned mesh colour pass (0x001A2B70). Names inferred. */
#include <stdint.h>

typedef struct R4gMat44 { float m[16]; } R4gMat44;

extern const char r4g_passName27B5C0[];          /* 0x0027B5C0 */
extern int32_t    aac_g1E2440;                   /* 0x001E2440 */
extern int32_t    r4d_g1E2450;                   /* 0x001E2450 */
extern uint32_t   r4e_rs1E245C;                  /* 0x001E245C */
void  r4f_PerfBegin1D60E0();                     /* begin/end marker (called with and without arguments) */
void  sub_001A1D50(int v);
void  r4c_TargetSelect(int v);
int   __stdcall r4f_GetTexture1D3A80(int stage);
int   r4g_WhiteTex1A7270(void);
void  __stdcall r4f_SetTexture1D3AB0(int stage, int tex);
void  r4j_BlendByFormat(int fmt, int v);
void  __stdcall sub_001D4720(int v);
void  __stdcall sub_001D2E10(int state, R4gMat44 *m);
R4gMat44 *__stdcall sub_001E522D(R4gMat44 *out, const R4gMat44 *a, const R4gMat44 *b);
void  __fastcall r4e_SetVSConst1D24F0(int reg, const R4gMat44 *m);
void  __fastcall r4f_SetVSConsts1D2490(int reg, const float *v);
void  r4f_SetBlendPreset(int pass);
void  __stdcall sub_001D5AC0(int type, int count, const void *data, int stride);
void  __fastcall sub_001D4350(int reg, int v);
void  __stdcall sub_001D55A0(int v);
void  __stdcall sub_001D5630(int v);
void  __stdcall r4e_Release1D5F50(int tex);

/* 0x001A2B70: draw one colour pass of a skinned mesh packet: mark the pass, select the
   target, swap in a white texture, load the combined world-view-projection and view-
   projection matrices and the pass alpha (colour w / 128) into vertex constants, set the
   pass blend, draw the packet's strips four vertices at a time, restore the render states
   and texture and close the mark. */
void r4g_ColourPass1A2B70(const uint8_t *pk, const float *color, int count, int pass)
{
    float c[4];
    R4gMat44 r;
    R4gMat44 proj;
    R4gMat44 view;
    R4gMat44 world;
    const uint8_t *p;
    int n;
    int tex;
    c[0] = 0.0f;
    c[1] = 0.0f;
    c[2] = 0.0f;
    c[3] = 0.0f;
    r4f_PerfBegin1D60E0(0xff0000ff, r4g_passName27B5C0);
    sub_001A1D50(1);
    r4c_TargetSelect(10);
    tex = r4f_GetTexture1D3A80(0);
    r4f_SetTexture1D3AB0(0, r4g_WhiteTex1A7270());
    r4j_BlendByFormat(0x44, 0);
    sub_001D4720(0);
    sub_001D2E10(0, &view);
    sub_001D2E10(1, &proj);
    sub_001D2E10(6, &world);
    sub_001E522D(&r, &world, &view);
    sub_001E522D(&r, &r, &proj);
    r4e_SetVSConst1D24F0(0, &r);
    sub_001E522D(&r, &view, &proj);
    r4e_SetVSConst1D24F0(8, &r);
    c[2] = 0.0f;
    c[1] = 0.0f;
    c[0] = 0.0f;
    c[3] = color[3] * 0.0078125f;
    r4f_SetVSConsts1D2490(0x19, c);
    r4f_SetBlendPreset(pass);
    p = pk + 0x10;
    for (n = (count - 4) / 8; n > 0; n--) {
        sub_001D5AC0(6, 4, p, 0x10);
        p += 0x40;
        sub_001D5AC0(6, 4, p, 0x10);
        p += 0x40;
    }
    sub_001D5AC0(6, 4, p, 0x10);
    sub_001D4350(0x40300, 1);
    aac_g1E2440 = 1;
    sub_001D55A0(1);
    sub_001D4350(0x4035c, 1);
    r4d_g1E2450 = 1;
    sub_001D5630(0);
    sub_001D4350(0x40358, 0x1010101);
    r4e_rs1E245C = 0x1010101;
    r4f_SetTexture1D3AB0(0, tex);
    if (tex)
        r4e_Release1D5F50(tex);
    r4f_PerfBegin1D60E0();
}
