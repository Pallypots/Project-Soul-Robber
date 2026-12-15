/* Area m1, file 733: positional sound volume and pan (0x000494D0). Names inferred. */
#include <stdint.h>

extern uint8_t *m1_scene42C8E4;             /* camera block: +0x154 view matrix, +0x184 eye */
extern uint8_t *g_playerObj;                /* 0x00420E98 */
extern const int8_t m1_volCurve2C7160[0x100];
extern double m1_dbgVec3DFFE0[3];           /* 0x003DFFE0 last listener-space offset */

int   m1_Thunk19B690(int id, int voice, int pan, int vol, int a, int b);
void  sub_00048F10(int voice, int a, const float *pos, int b, float range, int c);
int   sub_0019A590(int id);
int   sub_0019A580(int id);
int   sub_0019A480(int id);
void  sub_001ADA40(float *dst, const void *m);
void  sub_001AD9F0(float *dst, const float *a, const void *b);
float sub_001A3F50(float x);                /* sqrtf */
void  sub_001AE060(float *dst, const float *m);
void  m1_VecXform1AD9B0(float *dst, const float *m, const float *v);
float sub_001A3EC0(float y, float x);       /* atan2f */

/* 0x000494D0: plays sound id at pos. With a tracking handle it starts at
   centre pan/half volume and hands the voice to 0x00048F10 (range 280).
   Otherwise the volume falls with camera distance (12.8 per unit up to
   10, then from 128 down; mode-1 sounds through the 0x002C7160 curve)
   and the pan is the camera-space bearing (90 - degrees, wrapped to
   0..359); without a scene or player it plays at pan 90, volume 255. */
int m1_SoundAt0494D0(int id, const float *pos, int track)
{
    int mode, flat, r, vol, pan;
    float v[4];
    float m[16];
    float sq, d;

    if (track) {
        r = m1_Thunk19B690(id, 0, 0x5A, 0x80, 0x80, 0x80);
        if (r >= 0)
            sub_00048F10(r, 0x80, pos, 0, 280.0f, track);
        return r;
    }
    mode = sub_0019A590(id);
    flat = sub_0019A580(id);
    if (m1_scene42C8E4 && g_playerObj) {
        sub_001ADA40(m, m1_scene42C8E4 + 0x154);
        sub_001AD9F0(v, pos, m1_scene42C8E4 + 0x184);
        sq = v[2] * v[2];
        if (flat)
            sq += v[1] * v[1];
        sq += v[0] * v[0];
        d = sub_001A3F50(sq);
        if (10.0f > d)
            vol = (int)(double)(d * 12.8f);
        else
            vol = (int)(double)((d - 10.0f) * 0.45357144f + 128.0f);
        if ((uint32_t)vol > 0xFF)
            vol = 0xFF;
        if (mode == 1)
            vol = m1_volCurve2C7160[vol];
        sub_001AE060(m, m);
        m1_VecXform1AD9B0(v, m, pos);
        pan = 0x5A - (int)(double)(sub_001A3EC0(v[0], v[2]) * -57.295776f);
        while (pan > 0x167)
            pan -= 0x168;
        while (pan < 0)
            pan += 0x168;
        m1_dbgVec3DFFE0[0] = v[0];
        m1_dbgVec3DFFE0[1] = v[1];
        m1_dbgVec3DFFE0[2] = v[2];
    } else {
        pan = 0x5A;
        vol = 0xFF;
    }
    return m1_Thunk19B690(id, sub_0019A480(id), pan, vol, 0x80, 0x80);
}
