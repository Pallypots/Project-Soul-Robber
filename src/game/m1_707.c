/* Area m1, file 707: camera aim blend between the two launch setups (0x001023A0). Names inferred. */
#include <stdint.h>

typedef struct M1Cam707 {
    uint8_t unk000[0x54];
    float   yaw54;          /* +0x054 */
    uint8_t unk058[0xA0 - 0x58];
    float   aimA0[4];       /* +0x0A0 */
    float   distB0;         /* +0x0B0 */
    float   heightB4;       /* +0x0B4 */
} M1Cam707;
typedef struct M1Scr707 {
    uint8_t   unk000[0x8C];
    M1Cam707 *cam8C;        /* +0x08C */
    uint8_t   unk090[0x1AC - 0x90];
    float     blend1AC;     /* +0x1AC blend timer */
} M1Scr707;

extern M1Scr707 *m1_scr3F6130;
extern float     m1_frameRate42C85C;
extern const uint8_t m1_launchTbl278F64[];   /* aim vector, setup 0 */
extern const uint8_t m1_launchTbl278DF0[];   /* aim vector, setup 1 */
void sub_000F5D40(void *dst, const void *src);
void r4c_VecScale(float *out, const float *v, float k);
void sub_001ADAF0(float *out, const float *a, const float *b);
void afc_SetLaunch(void *o, float k, float a, float b, const void *v);
void sub_001AD940(float *m);
void sub_001AD8E0(float *d, const float *s, float a);
void sub_001AD9B0(float *out, const float *m, const float *v);
void sub_0001EF00(void *o, const float *v);

/* 0x1023A0: while the blend timer is below dur, blend the camera from launch
   setup 1 to 0 (mode 0) or 0 to 1 (mode 1): distance 23.5..43, height -84 and
   the aim vector, then advance the timer; once done, set the target setup
   directly. Finally rotate the aim by the camera yaw and apply it with y = w = 0.
   Inputs mode in ECX and dur in XMM1; written as ordinary parameters. Other
   modes do nothing while blending. */
void m1_CamBlend1023A0(int mode, float dur)
{
    M1Scr707 *s = m1_scr3F6130;
    M1Cam707 *c = s->cam8C;
    float *t = &s->blend1AC;
    float a, b, m[16], v[4], va[4], vb[4], w[4];

    if (dur > *t) {
        if (mode == 0)
            a = *t;
        else if (mode == 1)
            a = dur - *t;
        else
            return;
        a /= dur;
        b = 1.0f - a;
        c->distB0 = b * 23.5f + a * 43.0f;
        {
            float volatile h = -84.0f;   /* both setups use height -84; keeps cl from folding the sum */
            c->heightB4 = b * h + a * h;
        }
        sub_000F5D40(v, m1_launchTbl278F64);
        r4c_VecScale(va, v, a);
        sub_000F5D40(v, m1_launchTbl278DF0);
        r4c_VecScale(vb, v, b);
        sub_001ADAF0(c->aimA0, va, vb);
        r4c_VecScale(c->aimA0, c->aimA0, 1.0f);
        *t += m1_frameRate42C85C;
    } else if (mode == 0) {
        afc_SetLaunch(c, 1.0f, -84.0f, 43.0f, m1_launchTbl278F64);
    } else if (mode == 1) {
        afc_SetLaunch(c, 1.0f, -84.0f, 23.5f, m1_launchTbl278DF0);
    }
    sub_001AD940(m);
    sub_001AD8E0(m, m, c->yaw54);
    c->aimA0[3] = 0.0f;
    sub_001AD9B0(c->aimA0, m, c->aimA0);
    sub_000F5D40(w, c->aimA0);
    w[3] = 0.0f;
    w[1] = 0.0f;
    sub_0001EF00(c, w);
}
