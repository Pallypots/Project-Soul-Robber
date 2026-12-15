/* Area m1, file 718: turn toward the player (0x00170AF0). Names inferred. */
#include <stdint.h>

typedef struct M1TAnim718 { uint8_t unk00[8]; int32_t clip08; uint8_t unk0C[0x14 - 0x0C]; void *inst14; } M1TAnim718;
typedef struct M1TClip718 { uint8_t unk00[0x10]; float speed10; } M1TClip718;
typedef struct M1TAct718 {
    uint8_t     unk00[0x30];
    M1TAnim718 *anim30;         /* +0x30 */
    uint8_t     unk34[0x54 - 0x34];
    float       yaw54;          /* +0x54 */
    uint8_t     unk58[0x60 - 0x58];
    float       pos60[3];       /* +0x60 */
} M1TAct718;

extern uint8_t *g_playerObj;
extern float m1_frameTime42C858;

float sub_00113200(M1TAct718 *o, const float *target);      /* angle to target */
float sub_001B2770(const float *a, const float *b);         /* distance */
M1TClip718 *sub_00083120(M1TAnim718 *a, int clip);
void  sub_001AEDD0(void *inst, float v);

/* 0x00170AF0 (actor in ESI, written as a parameter): turns the yaw toward
   the player by at most 1 degree a frame within 20 units, 0.8 within 50,
   else 0.5; then sets the animation instance's speed to the clip speed
   times the angle. The original also stores a factor per range (1.5, 1,
   0.5, 0) that it never reads; kept as a volatile store. */
void m1_TurnToPlayer170AF0(M1TAct718 *o)
{
    float d, h, rate, step;
    volatile float factor;
    M1TClip718 *c;

    d = sub_00113200(o, (float *)(g_playerObj + 0x60));
    h = sub_001B2770(o->pos60, (float *)(g_playerObj + 0x60));
    if (20.0f >= h) {
        rate = m1_frameTime42C858 * 0.017453292f;
        factor = 1.5f;
    } else if (50.0f >= h) {
        rate = m1_frameTime42C858 * 0.013962635f;
        factor = 1.0f;
    } else {
        rate = m1_frameTime42C858 * 0.008726646f;
        if (80.0f >= h)
            factor = 0.5f;
        else
            factor = 0.0f;
    }
    step = d;
    if (step > rate)
        step = rate;
    if (-rate > step)
        step = -rate;
    o->yaw54 += step;
    c = sub_00083120(o->anim30, o->anim30->clip08);
    sub_001AEDD0(o->anim30->inst14, c->speed10 * d);
}
