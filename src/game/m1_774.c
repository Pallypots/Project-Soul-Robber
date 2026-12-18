/* Area m1, file 774: debris burst launch (0x001977A0). Names inferred. */
#include <stdint.h>

typedef struct M1Part774 {
    float    rot[4][4];     /* +0x00 spin */
    float    off30[4];      /* +0x30 launch vector */
    float    m40[4][4];     /* +0x40 scale rows + position */
    uint32_t flags90;       /* +0x90 */
    uint8_t  unk094[0x108 - 0x94];
} M1Part774;
typedef struct M1Rig774 { uint8_t unk000[0xC4]; M1Part774 *partsC4; } M1Rig774;
typedef struct M1Src774 {
    uint8_t   unk000[0x20];
    M1Rig774 *rig20;        /* +0x20 */
    uint8_t   unk024[0x60 - 0x24];
    float     pos60[4];     /* +0x60 */
    float     s70, s74, s78, s7C;   /* +0x70 scale */
} M1Src774;
typedef struct M1Burst774 {
    M1Src774 *src0;         /* +0x00 */
    int32_t   mode4;        /* +0x04 */
    float     arc8[13][2];  /* +0x08 per part: gravity, launch speed */
} M1Burst774;

extern float a50_frameUnits;
int  sub_001C7EE1(void);                                     /* rand */
void sub_001AD940(float *m);                                 /* identity */
void sub_001ADBA0(float *d, const float *s, float k);        /* scale */
void sub_001ADAF0(float *out, const float *a, const float *b);
void sub_001AD8B0(float *d, const float *s, float a);        /* rotate X */
void sub_001AD8E0(float *d, const float *s, float a);        /* rotate Y */
void sub_001AD910(float *d, const float *s, float a);        /* rotate Z */
void sub_001AD9B0(float *out, const float *m, const float *v);

/* Field at byte offset off from the walk pointer, reloaded so cl keeps the +0x60 base. */
#define PE(off) ((float *)(pb + (off)))

/* 0x1977A0: launch the 13 debris parts of burst b (mode in ECX, written as a
   parameter): mode 0 = small (scale 0.3), 1 = full size. Each part gets a random
   launch arc (speed and gravity), its scale and position matrix, a random spin
   and a launch direction fanned evenly around Y. */
void m1_DebrisBurst1977A0(M1Burst774 *b, int mode)
{
    M1Src774 *q;
    M1Part774 *pt;
    float m[16], vel[4], a, h, s;
    uint8_t *pe, *pb;                /* walks the parts at +0x60 like the original */
    float volatile two = 2.0f;  /* keeps the two multiplies by 2 */
    int i;

    if (b == 0)
        return;
    q = b->src0;
    if (mode == 0) {
        q->s70 = q->s74 = q->s78 = 0.3f;
        q->s7C = 1.0f;
    } else if (mode == 1) {
        q->s70 = q->s74 = q->s78 = 1.0f;
        q->s7C = 1.0f;
    }
    b->mode4 = mode;
    pt = q->rig20->partsC4 + 1;
    pe = (uint8_t *)pt + 0x60;
    for (i = 0; i < 13; i++, pt++, pe += sizeof(M1Part774)) {
        pb = *(uint8_t *volatile *)&pe;
        *(uint32_t *)PE(0x30) |= 0x40;
        vel[0] = 0.0f; vel[1] = 0.0f; vel[2] = 0.0f; vel[3] = 1.0f;
        if (b->mode4 == 0) {
            a = ((float)(sub_001C7EE1() % 1101) - 180.0f) * 0.01f + 6.0f;
            h = (((float)(sub_001C7EE1() % 101) - 30.0f) * 0.1f + 26.0f) / a50_frameUnits;
            vel[2] = ((float)(sub_001C7EE1() % 151) - 40.0f) * 0.001f * a50_frameUnits + 0.7f;
        } else {
            a = ((float)(sub_001C7EE1() % 1541) - 90.0f) * 0.01f + 8.2f;
            h = (((float)(sub_001C7EE1() % 101) - 30.0f) * 0.1f + 25.0f) / a50_frameUnits;
            vel[2] = ((float)(sub_001C7EE1() % 491) - 50.0f) * 0.001f * a50_frameUnits + 1.0f;
        }
        s = a / h * two * two;
        b->arc8[i][0] = (a - s * h * 0.5f) * 8.0f / (h * h);
        b->arc8[i][1] = s;
        sub_001AD940(PE(-0x20));
        sub_001ADBA0(PE(-0x20), PE(-0x20), q->s70);
        sub_001ADBA0(PE(-0x10), PE(-0x10), q->s74);
        sub_001ADBA0(PE(0), PE(0), q->s78);
        sub_001ADAF0(PE(0x10), q->pos60, PE(-0x30));
        sub_001AD940(pt->rot[0]);
        sub_001AD8B0(pt->rot[0], pt->rot[0], ((float)(sub_001C7EE1() % 8) + 3.0f) * 3.14159274f * (1.0f / 180.0f) * a50_frameUnits);
        sub_001AD8E0(pt->rot[0], pt->rot[0], ((float)(sub_001C7EE1() % 8) + 6.0f) * 3.14159274f * (1.0f / 180.0f) * a50_frameUnits);
        sub_001AD910(pt->rot[0], pt->rot[0], ((float)(sub_001C7EE1() % 8) + 9.0f) * 3.14159274f * (1.0f / 180.0f) * a50_frameUnits);
        sub_001AD940(m);
        sub_001AD8E0(m, m, (float)i * (1.0f / 13.0f) * 6.28318548f - 3.14159274f);
        sub_001AD9B0(PE(-0x30), m, vel);
        PE(-0x30)[1] = 0.0f - s;
    }
}
