/* Area m1, file 732: lunge enemy state (0x00141820). Names inferred. */
#include <stdint.h>

typedef struct M1LExt732 { uint8_t unk00[4]; int32_t flags04; } M1LExt732;
typedef struct M1LMdl732 { uint8_t unk00[0x10]; uint32_t flags10; uint8_t unk14[0x30 - 0x14]; void *anim30; } M1LMdl732;
typedef struct M1LAct732 {
    uint8_t    unk000[0x20];
    uint32_t   flags020;        /* +0x020 bit 0, bit 16 */
    uint8_t    unk024[0x4C - 0x24];
    uint32_t   flags04C;        /* +0x04C */
    uint8_t    unk050[0x58 - 0x50];
    int32_t    step058;         /* +0x058 */
    uint8_t    unk05C[0x68 - 0x5C];
    float      f068;            /* +0x068 */
    uint8_t    unk06C[0x74 - 0x6C];
    float      t074;            /* +0x074 */
    uint8_t    unk078[0xFC - 0x78];
    float      yaw0FC;          /* +0x0FC */
    float      dist100;         /* +0x100 */
    uint8_t    unk104[0x278 - 0x104];
    M1LExt732 *ext278;          /* +0x278 */
} M1LAct732;

extern float m1_frameTime42C858;
extern float b16_frameDelta;                /* 0x0042C85C */
extern int (*m1_chkFn31D0B8)(M1LMdl732 *m, M1LAct732 *a, const void *tbl);
extern const uint8_t m1_chk2797C8[];

float sub_001A3F30(float a);                /* |angle| */
int   sub_000833E0(void *anim);
void  sub_00113090(M1LMdl732 *m, M1LAct732 *a, int st);
int   m1_AiGoto113040(M1LMdl732 *m, M1LAct732 *a, int st);

/* 0x00141820: step 0 waits out the timer and plays the crouch (0x3E/0x3F
   while marked, else 0x60/0x61 by side); step 1 waits 60 frames of
   time; step 2 lunges (0x27) when unmarked, ready for 120 frames,
   flagged, within 20 and turned at least 40 degrees, else after the
   animation strikes (0xA), jumps (0x29), waits 60 frames (0xC) or
   closes in (0x28 within 50, else 0xC). */
void m1_Lunge141820(M1LMdl732 *m, M1LAct732 *a)
{
    M1LExt732 *e = a->ext278;
    volatile uint32_t f;        /* keeps the two separate flag tests */
    volatile int vk;            /* keeps the two add forms of the pick */
    float d;
    int k;

    switch (a->step058) {
    case 0:
        if (!(0.0f >= a->t074))
            return;
        if (e->flags04 < 0)
            vk = (*((uint8_t *)a + 0x22) & 1) + 0x3E;
        else
            vk = (*((uint8_t *)a + 0x22) & 1) + 0x60;
        sub_00113090(m, a, vk);
        m->flags10 = (m->flags10 & ~0x20u) | 6;
        a->step058++;
        return;
    case 1:
        if (!(a->f068 >= 60.0f / m1_frameTime42C858 * b16_frameDelta))
            return;
        m->flags10 &= ~6u;
        a->step058++;
        return;
    case 2:
        d = a->dist100;
        f = a->flags020;
        if (e->flags04 >= 0 && a->f068 >= 120.0f / m1_frameTime42C858 * b16_frameDelta
            && (f & 0x10000) && (f & 1) && 20.0f >= d
            && sub_001A3F30(a->yaw0FC) >= 0.6981317f) {
            k = 0x27;
            goto go;
        }
        if (!sub_000833E0(m->anim30))
            return;
        if (m1_chkFn31D0B8(m, a, m1_chk2797C8)) {
            k = 0xA;
            goto go;
        }
        f = a->flags020;
        if (f & 0x10000) {
            if (f & 1) {
                k = 0x29;
                goto go;
            }
            a->t074 = 60.0f / m1_frameTime42C858 * b16_frameDelta;
        } else {
            k = 0x28;
            if (50.0f >= d)
                goto go;
        }
        k = 0xC;
    go:
        a->flags04C |= 0x18;
        e->flags04 &= 0x7FFFFFFF;
        m1_AiGoto113040(m, a, k);
        return;
    }
}
