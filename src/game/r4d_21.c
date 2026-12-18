/* Area r4d, file 21: voice position and volume (0x001AB640) and volume (0x001AB4E0). Names inferred. */
#include "r4d.h"
#pragma intrinsic(sin, cos, log10)
#pragma float_control(precise, off)   /* lets cl emit fsin/fcos inline like the original */

extern float aac_g365170[];           /* per-voice range factor */
void OOG_STDCALL sub_00222795(void *o, float x, float y, float z, int apply);
void OOG_STDCALL sub_00222795b(void *o, float x, float y, float z, int apply); /* same; keeps both calls */
void OOG_STDCALL sub_002227CD(void *o, void *params);
void r4f_VoiceVolume1AB4E0(int v, int vol);

typedef struct R4dVolItem21 {
    uint16_t kind, w2, w4, w6; float f8; float level; void *voice; void *desc;
} R4dVolItem21;
typedef struct R4dVolList21 { int32_t count; R4dVolItem21 *items; R4dVolItem21 item; } R4dVolList21;
extern void   *r4f_voiceH40E5D8[];
extern uint8_t r4d_volDesc27B810[];
static int32_t r4d_firstVoice;        /* 0x0040EDC8, set once (guard bit at 0x0040EDCC) */
static uint32_t r4d_firstVoiceSet;
void OOG_STDCALL sub_00222625(void *dev, R4dVolList21 *list);

/* 0x001AB4E0: set voice v's volume vol (0 = silent): level = log10(vol / 16383) * 0.15625
   + 1, clamped to 0..1, sent to the device as a one-item parameter list. */
void r4f_VoiceVolume1AB4E0(int v, int vol)
{
    R4dVolList21 l;
    R4dDrvVoice *p;
    void *h = r4f_voiceH40E5D8[v];
    float f, g;

    if (!h)
        return;
    if (!(r4d_firstVoiceSet & 1)) {
        r4d_firstVoiceSet |= 1;
        r4d_firstVoice = v;
    }
    p = &r4d_drvVoices40CF50[v];
    if (!p->b28 || p->id00 == -1 || v >= 0x2D)
        return;
    if (vol > 0) {
        f = (float)(log10(vol * 6.10388815e-05f) * 0.15625f + 1.0f);
        if (0.0f > f)
            g = 0.0f;
        else if (f > 1.0f)
            g = 1.0f;
        else
            g = f;
    } else {
        g = 0.0f;
    }
    p->f0C = vol;
    l.count = 1;
    l.item.voice = h;
    l.item.kind = 1;
    l.items = &l.item;
    l.item.w2 = 0;
    l.item.w4 = 0;
    l.item.w6 = 0;
    l.item.f8 = 0.0f;
    l.item.level = g;
    l.item.desc = r4d_volDesc27B810;
    sub_00222625(r4d_drvDev40E690, &l);
    sub_00223F9C();
}

/* 0x001AB640: place voice v. dist 0..255 becomes a radius (linear below 127, then
   scaled by the voice's range factor), angle in degrees (0 and 90 exact) gives the
   x/y offset; dist 0x80 at 90 degrees is the fixed centre position. Then read back the
   voice parameters and set its volume, scaled by the fade step when the voice fades. */
void r4d_VoicePlace1AB640(unsigned int vol, unsigned int angle, unsigned int dist, int v)
{
    uint8_t params[0x60];
    float d = (float)dist;
    float r, x, y, a;
    volatile float zero = 0.0f;           /* keeps 0 - x a subtraction */

    if (127.0f > d)
        r = d * 0.00787401572f;
    else if (d == 255.0f)
        r = 255.0f;
    else
        r = (aac_g365170[v] - 10.0f) * 0.000781250012f * (d - 127.0f) + 1.0f;
    if (angle == 90) {
        x = 0.0f;
        y = r;
    } else if (angle == 0) {
        x = r;
        y = 0.0f;
    } else {
        a = (float)angle * 0.0174532924f;
        x = (float)(cos(a) * r);
        y = (float)(sin(a) * r);
    }
    if (dist == 0x80 && angle == 90) {
        if (r4d_drvObjs40E518[v])
            sub_00222795b(r4d_drvObjs40E518[v], 0.0f, 0.800000012f, 0.0f, 0);
    } else {
        if (r4d_drvObjs40E518[v])
            sub_00222795(r4d_drvObjs40E518[v], zero - x, zero - y, 0.0f, 0);
    }
    sub_002227CD(r4d_drvObjs40E518[v], params);
    if (r4d_drvVoices40CF50[v].b2A == 1) {
        double t = r4d_g40E6AA ? (double)(r4d_g40E6AC - r4d_g40E6B0) * 0.01 : 1.0;
        r4f_VoiceVolume1AB4E0(v, (int)((double)vol * t));
        return;
    }
    r4f_VoiceVolume1AB4E0(v, vol);
}
