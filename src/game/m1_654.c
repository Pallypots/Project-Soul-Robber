/* Area m1, file 654: aim at Jack by input kind (0x0010D110). Names inferred. */
#include <stdint.h>

typedef struct M1AimIn654 { uint8_t unk00[8]; int32_t kind08; } M1AimIn654;
typedef struct M1AimO654 {
    uint8_t     unk00[0x30];
    M1AimIn654 *in30;       /* +0x30 */
    uint8_t     unk34[0x60 - 0x34];
    float       pos60[4];   /* +0x60 */
} M1AimO654;
typedef struct M1AimS654 {
    uint8_t unk00[0x54];
    float   dist54;         /* +0x54 */
    float   range58;        /* +0x58 */
    uint8_t unk5C[0xD0 - 0x5C];
    int32_t modeD0;         /* +0xD0 */
    uint8_t unkD4[4];
    float   speedD8;        /* +0xD8 */
    float   speedDC;        /* +0xDC */
    uint8_t unkE0[0x174 - 0xE0];
    int32_t locked174;      /* +0x174 */
} M1AimS654;
typedef struct M1AimStep654 { float frac; float mul; } M1AimStep654;
extern const M1AimStep654 m1_aimSteps31A0AC[];  /* 0x0031A0AC, ends with a negative frac */
extern uint8_t    m1_stats41FEC0[];
extern M1AimO654 *g_playerObj;
M1AimS654 *sub_0001D960(M1AimO654 *o, int k);
void sub_000C4250(void *s, float *a, float *b);
int  sub_000EE470(M1AimO654 *o, int mode, const float *v, float speed, float *out);
void aab_Vec1AD9F0(float *d, const float *a, const float *b);
int  sub_000D3BF0(void *stats, void *o, int n, const float *tgt, const float *dir);

/* 0x0010D110: for input kinds 0x20, 0x22 and 0x25 (modes 1, 2 and 5) steer
   o toward the stick target; mode 2 picks its speed from the step table by
   how far along the range o is (0.2 in mode 1 of the aim). Once on target,
   lock onto Jack when 0x0D3BF0 agrees. regargs: o=ESI. */
void m1_AimJack10D110(M1AimO654 *o)
{
    struct {
        float spd;
        float pt[4];
        float d[4];
        float e[4];
        float v[4];
        float x, y;
    } l;
    M1AimS654 *s;
    int mode, i;
    const float *f;
    volatile int vm;    /* keeps one 0x0C4250 call (cl copies it per mode) */

    if (o == 0)
        for (;;);
    sub_0001D960(o, 0xD);
    s = sub_0001D960(o, 5);
    s->locked174 = 0;
    switch (o->in30->kind08) {
    case 0x20: mode = 1; goto aim;
    case 0x22: mode = 2; goto aim;
    case 0x25: mode = 5; goto aim;
    }
    return;
aim:
    sub_000C4250(m1_stats41FEC0, l.v, l.pt);
    l.x = l.pt[0];
    l.y = l.pt[1];
    vm = mode;
    if (vm == 2) {
        if (s->modeD0 == 1)
            l.spd = 0.2f;
        else
            for (i = 0, f = &m1_aimSteps31A0AC[0].frac; *f >= 0.0f; i++, f += 2)
                if (s->dist54 >= s->range58 * *f) {
                    l.spd = m1_aimSteps31A0AC[i].mul * s->speedD8;
                    break;
                }
    } else
        l.spd = s->speedDC;
    if (sub_000EE470(o, mode, l.v, l.spd, l.e) != 1)
        return;
    aab_Vec1AD9F0(l.d, g_playerObj->pos60, o->pos60);
    l.d[3] = 1.0f;
    if (sub_000D3BF0(m1_stats41FEC0, o, mode, l.e, l.d) == 1)
        s->locked174 = 1;
}
