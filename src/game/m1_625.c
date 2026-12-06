/* Area m1, file 625: stick rotation gesture (0x000CD180). Names inferred. */
#include <stdint.h>
#include <xmmintrin.h>

typedef struct M1Spin625 {
    int32_t st00;             /* 0 start, 1 idle, 2 first quadrant seen, 3 turning */
    int32_t unk04;
    int32_t t08;              /* frames since the last step */
    int32_t n0C;              /* quadrants passed */
    int32_t cur10;            /* current quadrant */
    int32_t dir14;            /* +1 or -1 */
    int32_t next18;           /* expected next quadrant */
    int32_t prev1C;           /* quadrant the other way */
    uint8_t unk20[0x8C - 0x20];
} M1Spin625;
typedef struct M1Pads625 { uint8_t unk000[0x200]; M1Spin625 spin200[4]; } M1Pads625;
extern float m1_frameUnits42C858;      /* 0x0042C858 */
int m1_StickQuad0CCC90(void);

/* 0x000CD180: follow pad i's left stick round the four diagonal quadrants.
   Returns the turn direction (+1/-1) once four steps in a row go the same
   way, else 0; a pause of 20 frames resets the gesture. */
int m1_StickSpin0CD180(M1Pads625 *p, int i)
{
    M1Spin625 *volatile sv = &p->spin200[i];
    M1Spin625 *s = sv;
    int q, d, n;
    volatile int zero = 0;    /* keeps the jl test on q - 1 */

    switch (s->st00) {
    case 0:
        s->n0C = 0;
    case 1:
        q = m1_StickQuad0CCC90();
        if (q < 0)
            return 0;
        s->n0C++;
        s->cur10 = q;
        s->next18 = q + 1;
        if (q + 1 > 3)
            s->next18 = 0;
        s->prev1C = q - 1;
        if (q - 1 < zero)
            s->prev1C = 3;
        s->t08 = 0;
        s->st00 = 2;
        return 0;
    case 2:
        if (s->t08 >= 20)
            break;
        q = m1_StickQuad0CCC90();
        if (q >= 0 && q != s->cur10) {
            d = 0;
            if (q == s->next18)
                d = 1;
            if (q == s->prev1C)
                d = -1;
            else if (d == 0)
                goto tick;
            s->cur10 = q;
            s->n0C++;
            s->dir14 = d;
            s->next18 = q + d;
            if (q + d > 3)
                s->next18 = 0;
            if (s->next18 < 0)
                s->next18 = 3;
            s->t08 = 0;
            s->st00 = 3;
            return 0;
        }
    tick:
        s->t08 = _mm_cvtt_ss2si(_mm_set_ss((float)s->t08 + m1_frameUnits42C858));
        return 0;
    case 3:
        if (s->t08 >= 20)
            break;
        q = m1_StickQuad0CCC90();
        if (q < 0 || q == s->cur10 || q != s->next18)
            return 0;
        n = ++s->n0C;
        d = s->dir14;
        s->cur10 = q;
        s->next18 = q + d;
        if (q + d > 3)
            s->next18 = 0;
        if (s->next18 < 0)
            s->next18 = 3;
        if (n < 4)
            return 0;
        s->n0C = 0;
        s->t08 = 0;
        return d;
    default:
        return 0;
    }
    s->n0C = 0;
    s->cur10 = 0;
    s->dir14 = 0;
    s->next18 = 0;
    s->prev1C = 0;
    s->st00 = 1;
    s->t08 = 0;
    return 0;
}
