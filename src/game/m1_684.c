/* Area m1, file 684: flyer AI think (0x1684F0). Names inferred. */
#include <stdint.h>

/* Per-file views. */
typedef struct M1Pos684 { uint8_t unk00[0x60]; float pos60[4]; } M1Pos684;
typedef struct M1Rec684 {
    uint32_t  flags00;      /* +0x00 */
    uint8_t   unk04[0x18 - 0x04];
    float     range18;      /* +0x18 leash range */
    uint8_t   unk1C[0x2C - 0x1C];
    float     home2C[4];    /* +0x2C */
    uint8_t   unk3C[0x40 - 0x3C];
    M1Pos684 *tgt40;        /* +0x40 */
} M1Rec684;
typedef struct M1Ai684 {
    uint8_t   unk00[0x54];
    int32_t   state54;      /* +0x54 */
    uint8_t   unk58[0x5C - 0x58];
    float     t5C;          /* +0x5C */
    float     t60;          /* +0x60 */
    uint8_t   unk64[0x74 - 0x64];
    M1Rec684 *rec74;        /* +0x74 */
} M1Ai684;
typedef struct M1Obj684 {
    uint8_t  unk000[0x54];
    float    yaw54;         /* +0x54 */
    uint8_t  unk058[0x60 - 0x58];
    float    pos60[4];      /* +0x60 */
    uint8_t  unk070[0x88 - 0x70];
    float    f88;           /* +0x88 */
    uint8_t  unk08C[0x128 - 0x8C];
    uint8_t  b128;          /* +0x128 */
} M1Obj684;

extern M1Pos684 *aab_player;              /* 0x00420E98 */
extern float m1_frameTime42C858;          /* 0x0042C858 */
extern float m1_frameRate42C85C;          /* 0x0042C85C */
M1Pos684 *sub_000C7130(M1Obj684 *o);
float sub_001B2770(const float *a, const float *b);   /* XZ distance */
float sub_00113290(M1Obj684 *o, const float *p);      /* angle to point */
void  m1_FxJitter167D00(M1Ai684 *s);                  /* regargs: s=EAX */
int   sub_001671D0(M1Obj684 *o, M1Ai684 *s, int next);
int   sub_001C7EE1(void);

/* 0x001684F0: flyer think. Measures the player, the home point and the
   partner (0x000C7130); leaving the leash range sends it home (state 2).
   States: 0 takes off and waits 2..4 s, 1 counts down, 2 turns toward
   home until back in range, 3 sways left or right until the wait ends.
   When a counted step passes and the air time is long enough it attacks
   the player in front of it (state 3/7) or the partner (state 6). */
void m1_FlyerThink1684F0(M1Obj684 *o, M1Ai684 *s)
{
    M1Pos684 *pl = aab_player;
    M1Rec684 *r = s->rec74;
    M1Pos684 *other;
    float dHome, dOther, yOther, aOther, aHome, dPl, yPl, aPl;
    int count;

    other = sub_000C7130(o);
    dPl = sub_001B2770(o->pos60, pl->pos60);
    dHome = sub_001B2770(o->pos60, r->home2C);
    dOther = -1.0f;
    aPl = sub_00113290(o, pl->pos60);
    aHome = sub_00113290(o, r->home2C);
    yPl = o->pos60[1] - pl->pos60[1];
    aOther = 0.0f;
    yOther = 0.0f;
    count = 0;
    if (other) {
        dOther = sub_001B2770(o->pos60, other->pos60);
        aOther = sub_00113290(o, other->pos60);
        yOther = o->pos60[1] - other->pos60[1];
    }
    o->f88 = 0.0f - m1_frameRate42C85C * 30.0f * m1_frameTime42C858;
    if (s->state54 != 0) {
        if (dHome > r->range18) {
            r->flags00 |= 0x80000000u;
            s->state54 = 2;
        } else if (o->b128 & 6) {
            count = -1;
            o->yaw54 = (float)(sub_001C7EE1() % 10 - 5) * 0.1f * 3.14159274f + o->yaw54 + 3.14159274f;
        }
    }
    switch (s->state54) {
    case 0:
        r->flags00 &= 0xE3F58A73u;
        m1_FxJitter167D00(s);
        r->flags00 |= 0x80480;
        s->t5C = (float)(sub_001C7EE1() % 20 + 20) * 0.1f;
        s->state54++;
    case 1:
        if (0.0f > s->t5C) {
            s->state54 = 3;
            s->t5C = (float)(sub_001C7EE1() % 5) * 0.1f;
            if (sub_001C7EE1() & 1)
                r->flags00 |= 0x200;
            else
                r->flags00 &= ~0x200u;
            break;
        }
        count++;
        break;
    case 2:
        if (aHome > 1.04719758f)
            o->yaw54 = m1_frameTime42C858 * 0.0872664675f + o->yaw54;
        else if (1.04719758f > aHome)
            o->yaw54 = o->yaw54 - m1_frameTime42C858 * 0.0872664675f;
        if (r->range18 > dHome) {
            r->flags00 &= 0x7FFFFFFFu;
            s->state54--;
        }
        break;
    case 3:
        if (r->flags00 & 0x200)
            o->yaw54 = o->yaw54 - m1_frameTime42C858 * 0.0872664675f;
        else
            o->yaw54 = m1_frameTime42C858 * 0.0872664675f + o->yaw54;
        if (0.0f > s->t5C) {
            s->state54 = 1;
            s->t5C = (float)(sub_001C7EE1() % 20 + 20) * 0.1f;
        }
        count++;
        break;
    }
    if (count <= 0)
        return;
    if (!(s->t60 > 60.0f / m1_frameTime42C858 * m1_frameRate42C85C))
        return;
    if (r->flags00 & 0xA0000000u)
        return;
    if (60.0f > dPl && 30.0f > yPl && yPl > -30.0f && 0.52359879f > aPl && aPl > -0.52359879f) {
        if (!(r->flags00 & 0x20)) {
            if (s->state54 != 3 && (sub_001C7EE1() & 1)) {
                r->flags00 |= 0x20000;
                sub_001671D0(o, s, 3);
                return;
            }
            s->state54 = 3;
            s->t5C = (float)(sub_001C7EE1() % 5) * 0.1f;
            return;
        }
        sub_001671D0(o, s, 7);
        return;
    }
    if (other && 90.0f > dOther && 30.0f > yOther && yOther > -30.0f
        && 0.785398185f > aOther && aOther > -0.785398185f) {
        r->tgt40 = other;
        sub_001671D0(o, s, 6);
    }
}
