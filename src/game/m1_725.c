/* Area m1, file 725: hit an object with the player's weapon (0x000F60C0). Names inferred. */
#include <stdint.h>

typedef struct M1HObj725 {
    uint8_t unk000[0x60];
    float   pos060[4];          /* +0x060 */
    uint8_t unk070[0xD8 - 0x70];
    float   off0D8[4];          /* +0x0D8 body centre offset */
    float   rad0E8;             /* +0x0E8 body radius */
} M1HObj725;
typedef struct M1Sph725 { float c[4]; float r; } M1Sph725;
typedef struct M1Cap725 { float a[4]; float r10; float h14; } M1Cap725;

extern uint8_t g_stats[];                   /* 0x0041FEC0 */
extern uint8_t *g_playerObj;

void m1_TgtInfo0C4250(void *stats, M1Cap725 *cap, float *size);
void sub_001ADAF0(float *dst, const float *a, const float *b);   /* add */
int  sub_000EE2B0(M1Sph725 *s, M1Cap725 *c, float *hit);         /* sphere vs capsule */
void sub_001AD9F0(float *dst, const float *a, const float *b);   /* subtract */
void sub_001AD7E0(float *dst, const float *v);                   /* normalise */
int  sub_000D3BF0(void *stats, M1HObj725 *o, int kind, float *hit, float *dir);
void sub_000F5D40(float *dst, const float *src);

/* 0x000F60C0: tests the player's weapon capsule against the object's
   body sphere; on a hit applies it (0x000D3BF0) with the flat direction
   from the body to the player, stores the hit point (w = 1) in out and
   returns 0x000D3BF0's result; -1 without object or hit. */
int m1_WeaponHit0F60C0(M1HObj725 *o, int kind, float *out)
{
    M1Cap725 cap;
    M1Sph725 sph;
    float size[4], dir[4], hit[4];
    int r;

    if (!o)
        return -1;
    m1_TgtInfo0C4250(g_stats, &cap, size);
    cap.r10 = size[0];
    cap.h14 = size[1];
    sub_001ADAF0(sph.c, o->pos060, o->off0D8);
    sph.r = o->rad0E8;
    if (!sub_000EE2B0(&sph, &cap, hit))
        return -1;
    sub_001AD9F0(dir, (float *)(g_playerObj + 0x60), sph.c);
    dir[3] = 0.0f;
    dir[1] = 0.0f;
    sub_001AD7E0(dir, dir);
    r = sub_000D3BF0(g_stats, o, kind, hit, dir);
    if (out) {
        sub_000F5D40(out, hit);
        out[3] = 1.0f;
    }
    return r;
}
