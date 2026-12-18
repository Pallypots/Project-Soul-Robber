/* Area m1, file 772: loading icon frame (0x00052520). Names inferred. */
#include <stdint.h>
#include <intrin.h>

typedef struct M1Blit772 {      /* as R4gBlitRect (r4g_16.c) */
    float color00[3];
    float alpha0C;
    float dst10[2];
    float src18[2];
    float dstEnd20[2];
    float srcEnd28[2];
    float z30;
} M1Blit772;

extern int32_t  r1h_res3E120C;              /* 0x003E120C buffer index */
extern int32_t  r1e_res3E1204[2];           /* 0x003E1204 packet starts */
extern int32_t  r1e_h2DCD48;                /* 0x002DCD48 */
extern uint32_t m1_vsync42C918[2];          /* 0x0042C918 64-bit frame counter */
extern int32_t  m1_interl42CAF0;            /* 0x0042CAF0 */
extern uint8_t  m1_fbA3DE700[];             /* 0x003DE700 */
extern uint8_t  m1_fbB3DE610[];             /* 0x003DE610 */
extern uint8_t  a19_g3DE5B0[];              /* 0x003DE5B0 */

int  sub_001B9CA0(int pkt, int tex);
void r4g_BlitRect1A5990(M1Blit772 *r);
int  r6b_ReturnZero();
int  m1_JobFrame586E0(int a);
int  sub_00102FA0(void *p, ...);

/* 0x52520: draw the loading icon (frame (counter / 4) % 4 of a strip 64
   texels wide) and its two bars into the current packet, wait while the
   packet is over 10 KB, then flip: present the frame buffer picked by the
   counter's low bit and switch packets. */
void m1_LoadIcon052520(void)
{
    int pkt = r1e_res3E1204[r1h_res3E120C];
    int end = sub_001B9CA0(pkt, r1e_h2DCD48);
    uint32_t idx;
    unsigned __int64 cell;
    __int64 lo64, hi64;
    float fv, u0, u1;
    int used;
    M1Blit772 r;
    void *fb;

    idx = (uint32_t)((((unsigned __int64)*(volatile uint32_t *)&m1_vsync42C918[1] << 32) | m1_vsync42C918[0]) >> 2) & 3;
    cell = __emulu(idx, 0x40);
    lo64 = ((__int64)((uint32_t)(cell >> 32) & 0x7FFFFFFF) << 32) | (uint32_t)cell;
    hi64 = (__int64)((unsigned __int64)((uint32_t)(cell >> 32) & 0x80000000) << 32);
    r.color00[0] = 50.0f;
    r.color00[1] = 50.0f;
    r.color00[2] = 45.0f;
    r.alpha0C = 128.0f;
    r.z30 = 0.0f;
    r.src18[1] = 0.0f;
    fv = (float)((double)lo64 + -(double)hi64);
    u1 = (fv + 64.0f) * 16.0f;
    r.srcEnd28[0] = u1;
    r.srcEnd28[1] = 896.0f;
    r.dst10[0] = 15.0f;
    r.dst10[1] = 336.0f;
    r.dstEnd20[0] = 95.0f;
    u0 = fv * 16.0f;
    r.src18[0] = u0;
    r.dstEnd20[1] = 392.0f;
    r4g_BlitRect1A5990(&r);
    r.src18[0] = u0;
    r.src18[1] = 896.0f;
    r.srcEnd28[0] = u1;
    r.srcEnd28[1] = 1792.0f;
    r.dst10[0] = 5.0f;
    r.dst10[1] = 392.0f;
    r.dstEnd20[0] = 85.0f;
    r.dstEnd20[1] = 448.0f;
    r4g_BlitRect1A5990(&r);
    r.src18[0] = 0.0f;
    r.src18[1] = 1792.0f;
    r.srcEnd28[0] = 4096.0f;
    r.srcEnd28[1] = 2240.0f;
    r.dst10[0] = 72.5f;
    r.dst10[1] = 420.0f;
    r.dstEnd20[0] = 392.5f;
    r.dstEnd20[1] = 448.0f;
    r4g_BlitRect1A5990(&r);
    used = end - pkt;
    while (*(volatile int *)&used >= 0x2800)
        ;
    r6b_ReturnZero(0, 0);
    m1_interl42CAF0 = m1_JobFrame586E0(0) == 0;
    fb = ((((unsigned __int64)m1_vsync42C918[1] << 32) | m1_vsync42C918[0]) & 1) ? m1_fbA3DE700 : m1_fbB3DE610;
    sub_00102FA0(fb, 0x800, 0x800, m1_interl42CAF0);
    r6b_ReturnZero(a19_g3DE5B0, m1_vsync42C918[0]);
    r1h_res3E120C ^= 1;
}
