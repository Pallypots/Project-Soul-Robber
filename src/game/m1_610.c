/* Area m1, file 610: place the player at the start point and aim (0x001060B0). Names inferred. */
#include <stdint.h>

typedef struct M1Aim610 {
    uint8_t  unk00[0x8C];
    uint8_t *obj8C;            /* +0x8C object (position at +0x60) */
} M1Aim610;

extern const float m1_start27916C[4];            /* 0x0027916C */
extern uint8_t     m1_stats41FEC0[];             /* 0x0041FEC0 player stats */
extern M1Aim610   *m1_aim3F6134;                 /* 0x003F6134 */
void sub_000F5D40(void *d, const void *s);       /* 16-byte copy */
void sub_000D1CA0(void *p, const float *pos);    /* place the player */
void sub_000CF330(void *p, const float *pos, float s);
void sub_000CF330b(void *p, const float *pos, float s);   /* alias: keeps the two aim calls apart */

/* 0x001060B0: put the player at the start point, then aim at the target
   object when there is one, else at (0, 0, 0, 1). */
void m1_PlaceStart1060B0(void)
{
    float home[4], p[4];
    sub_000F5D40(p, m1_start27916C);
    sub_000D1CA0(m1_stats41FEC0, p);
    if (m1_aim3F6134 != 0 && m1_aim3F6134->obj8C != 0) {
        sub_000CF330(m1_stats41FEC0, (float *)(m1_aim3F6134->obj8C + 0x60), 1.0f);
        return;
    }
    home[0] = 0.0f;
    home[1] = 0.0f;
    home[2] = 0.0f;
    home[3] = 1.0f;
    sub_000CF330b(m1_stats41FEC0, home, 1.0f);
}
