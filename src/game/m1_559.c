/* Area m1, file 559: camera swing toward the player's side (0x0018FF50). Names inferred. */
#include <stdint.h>
#include <xmmintrin.h>

typedef struct M1Cam559 { uint8_t unk000[0x1CA]; int16_t swing1CA; uint8_t unk1CC[0x18]; float rate1E4; } M1Cam559;
typedef struct M1Path559 { uint8_t unk00[0x0C]; float vC[4]; } M1Path559;
typedef struct M1Ai559 { uint8_t unk00[0x74]; M1Path559 *s74; } M1Ai559;
typedef struct M1Ob559 { uint8_t unk00[0x60]; float p60[4]; } M1Ob559;

extern M1Ob559 *g_playerObj;
extern float a50_framesPerSecond;
M1Cam559 *sub_00100110(void);
void  sub_000F5D40(float *d, const float *s);
void  sub_001AD7E0(float *d, const float *s);                     /* normalise */
void  sub_001AD9F0(float *d, const float *a, const float *b);     /* d = a - b */
float m1_Atan2f1A3EC0(float x, float z);

#define PI_F 3.1415927f

/* 0x0018FF50: start a camera swing: compare the flat heading of the route
   direction +0xC with the heading from o to the player and swing the camera at
   37 units per second toward that side. */
void m1_CamSwing18FF50(M1Ob559 *o, M1Ai559 *e)
{
    M1Cam559 *c = sub_00100110();
    float v[4], w[4], d;

    c->swing1CA = 1;
    sub_000F5D40(v, e->s74->vC);
    v[3] = 0.0f;
    v[1] = 0.0f;
    sub_001AD7E0(v, v);
    sub_001AD9F0(w, g_playerObj->p60, o->p60);
    w[3] = 0.0f;
    w[1] = 0.0f;
    sub_001AD7E0(w, w);
    d = m1_Atan2f1A3EC0(w[0], w[2]) - m1_Atan2f1A3EC0(v[0], v[2]);
    if (d > PI_F)
        d = d - 2.0f * PI_F;
    else if (-PI_F > d)
        d = d + 2.0f * PI_F;
    if (d > 0.0f)
        c->rate1E4 = 37.0f / a50_framesPerSecond;
    else
        c->rate1E4 = 0.0f - 37.0f / a50_framesPerSecond;
}
