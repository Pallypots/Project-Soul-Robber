/* Area m1, file 655: spawn a puff beside the boss (0x000EB840). Names inferred. */
#include <stdint.h>

typedef struct M1PfFx655 { uint8_t unk00[0xC]; uint8_t live0C; } M1PfFx655;
typedef struct M1PfO655 { uint8_t unk00[0x9A8]; M1PfFx655 *fx9A8[4]; } M1PfO655;
typedef struct M1PfP655 { uint8_t unk00[0xC]; float turn0C; float side10; float fwd14; } M1PfP655;
typedef struct M1PfE655 { uint8_t unk00[0x54]; float yaw54; uint8_t unk58[8]; float pos60[4]; } M1PfE655;
M1PfE655  *sub_000E23F0(int kind, int n);
void      *sub_0001D960(void *o, int k);
void       sub_001AD940(float *m);
void       sub_001AD8E0(float *d, const float *s, float a);
void       sub_001AD9B0(float *d, const float *m, const float *v);
void       sub_001ADAF0(float *d, const float *a, const float *b);
M1PfFx655 *sub_000ED630(int kind, int id, const float *pos, const float *rot, int n);

/* 0x000EB840: place a kind 5 effect at p's offset (side/forward in tenths)
   from boss 3, turned by p's degrees and wrapped to -pi..pi, in the first
   of o's four effect slots that is free. */
void m1_BossPuffEB840(M1PfO655 *o, M1PfP655 *p)
{
    float a[4];
    float b[4];
    float m[16];
    M1PfE655 *e;
    M1PfFx655 **fx;
    M1PfFx655 *r;
    int i;

    if (o == 0 || p == 0)
        return;
    e = sub_000E23F0(3, 0);
    sub_0001D960(e, 5);
    a[0] = 0.0f;
    a[1] = 0.0f;
    a[2] = 0.0f;
    a[3] = 1.0f;
    b[0] = 0.0f;
    b[1] = 0.0f - p->fwd14 * 10.0f;
    b[2] = 0.0f - p->side10 * 10.0f;
    b[3] = 1.0f;
    a[1] = p->turn0C * 0.0174532924f + e->yaw54;
    while (a[1] > 3.14159274f)
        a[1] -= 6.28318548f;
    while (-3.14159274f > a[1])
        a[1] += 6.28318548f;
    sub_001AD940(m);
    sub_001AD8E0(m, m, a[1]);
    sub_001AD9B0(b, m, b);
    sub_001ADAF0(b, e->pos60, b);
    b[3] = 1.0f;
    for (i = 0, fx = o->fx9A8; i < 4; i++, fx++)
        if (*fx == 0 || !((*fx)->live0C & 1))
            goto spawn;
    return;
spawn:
    a[0] = 0.0f;
    a[1] = 0.0f;
    a[2] = 0.0f;
    a[3] = 1.0f;
    a[1] = e->yaw54;
    r = sub_000ED630(2, 5, b, a, 7);
    if (r != 0)
        o->fx9A8[i] = r;
}
