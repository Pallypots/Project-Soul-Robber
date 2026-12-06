/* Area m1, file 581: pose rotation by preset index (0x0011F640). Names inferred. */
#include <stdint.h>

void sub_001AD940(float *m);                                         /* identity */
void rfl_MtxRotateAxis(float *d, const float *m, const float *axis, float a);

/* 0x0011F640 (regargs i=EAX m=ESI): resets m to identity, then rotates it by
   preset i's angles: z about row 2, y about row 1, x about row 0. The 26
   presets are a local table built on the stack. */
void m1_PresetRot11F640(int i, float *m)
{
    float t[26][4] = {
        { 0.0f, 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f, 0.0f },
        { 0.52359879f, 0.0f, 0.0f, 0.0f },
        { -0.52359879f, 0.0f, 0.0f, 0.0f },
        { 0.87266463f, 0.0f, 0.0f, 0.0f },
        { -0.87266463f, 0.0f, 0.0f, 0.0f },
        { 0.34906587f, 0.0f, -0.34906587f, 0.0f },
        { 0.34906587f, 0.0f, 0.34906587f, 0.0f },
        { -0.34906587f, 0.0f, -0.261799395f, 0.0f },
        { -0.34906587f, 0.0f, 0.261799395f, 0.0f },
        { 0.0f, 0.0f, -0.261799395f, 0.0f },
        { 0.0f, 0.0f, 0.261799395f, 0.0f },
        { 0.0f, 0.0f, -0.52359879f, 0.0f },
        { 0.0f, 0.0f, 0.52359879f, 0.0f },
        { 3.12413955f, 0.0f, 0.0f, 0.0f },
        { 1.57079637f, 0.0f, 0.0f, 0.0f },
        { 1.57079637f, 0.0f, 0.0f, 0.0f },
        { 3.14159274f, 0.0f, 0.0f, 0.0f },
        { -0.785398185f, 0.0f, 0.0f, 0.0f },
        { 2.79252696f, 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f, 0.0f },
        { 0.785398185f, 0.0f, 0.0f, 0.0f },
        { -2.79252696f, 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f, 0.0f },
        { -0.628318548f, 0.0f, 0.0f, 0.0f },
    };

    sub_001AD940(m);
    rfl_MtxRotateAxis(m, m, m + 8, t[i][2]);
    rfl_MtxRotateAxis(m, m, m + 4, t[i][1]);
    rfl_MtxRotateAxis(m, m, m, t[i][0]);
}
