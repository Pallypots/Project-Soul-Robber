/* Area m1, file 716: banner sprites reset (0x0006DC70). Names inferred. */
#include <stdint.h>
#include <intrin.h>

typedef struct M1Ban716 {
    uint8_t unk00[0x1C];
    float   scale1C;            /* +0x1C */
    uint8_t unk20[0x9C - 0x20];
} M1Ban716;

extern M1Ban716 m1_banner42AE5C[5];
extern float    m1_bannerScale42AE78[];   /* 0x0042AE78 = &m1_banner42AE5C[0].scale1C */

void sub_000150B0(M1Ban716 *s, int mode);
void sub_000150E0(M1Ban716 *s, int a);
void sub_00014E80(M1Ban716 *s);
int  a5b_GetVideoMode(void);

/* 0x0006DC70: restarts the five banner sprites: mode 3 (fast) or 2,
   scale 1, then steps banner i forward 70*i frames (fast) or 50*i.
   The original keeps an 8-way switch on the video mode whose cases are
   all empty; the __nop() bodies keep cl from deleting it (they only add
   no-op instructions). */
void m1_BannerReset6DC70(int fast)
{
    float *p;                   /* walks at the +0x1C scale field, like the original */
    M1Ban716 *s;
    volatile int i;             /* keeps the unrotated count loop test */
    int k50, k70;
    volatile int mode;          /* reloaded each pass, like the original's spill */

    k50 = 0;
    k70 = 0;
    mode = (fast != 0) + 2;
    p = m1_bannerScale42AE78;
    do {
        s = (M1Ban716 *)(p - 7);              /* back to the sprite start (-0x1C) */
        sub_000150B0(s, mode);
        if (!fast) {
            switch (a5b_GetVideoMode()) {
            case 0: __nop(); break;
            case 1: __nop(); break;
            case 2: __nop(); break;
            case 3: __nop(); break;
            case 4: __nop(); break;
            case 5: __nop(); break;
            case 6: __nop(); break;
            case 7: __nop(); break;
            }
        }
        *p = 1.0f;
        sub_000150E0(s, 0);
        for (i = 0; i < (fast ? k70 : k50); i++)
            sub_00014E80(s);
        p += sizeof(M1Ban716) / sizeof(float);
        k70 += 0x46;
        k50 += 0x32;
    } while ((intptr_t)p < (intptr_t)&m1_banner42AE5C[5].scale1C);   /* signed pointer compare (jl) */
}
