/* Area m1, file 426: enemy hit reaction. Names inferred. */
#include <stdint.h>
#include <xmmintrin.h>
#include "m1_enemy.h"

extern int16_t b7c_w3FDAE0[];
void *r1c_ListPlayMotion(M1Actor *o, void *list, int motion, int k);
void  sub_00033880(void *h, float *m);
void  sub_000C75E0(M1Actor *o);

/* 0x001792D0: react to a hit: kinds 1, 2, 3, 5, 10, 29 spawn the green hit effect at the hit
   point; 32 runs 0xC75E0; 34 and 35 are ignored while their cool-down runs, else start it
   (0.5, 1.5); other kinds return 0. Then take the damage and, at 0 health, free the slot word
   and go to state 5. Returns 1 when the hit counted. */
int m1_HitReact1792D0(M1Actor *o, M1EnemyAi *ai, M1Hit *hit)
{
    M1Enemy2State *st = ai->st;
    float col[4], m[16];
    void *h;
    __m128 hp;
    switch (hit->kind) {
    case 1: case 2: case 3: case 5: case 10: case 29:
        col[0] = 0.0f;
        col[1] = 1.0f;
        col[2] = 0.0f;
        col[3] = 1.0f;
        h = r1c_ListPlayMotion(o, o->motList, 1, 3);
        sub_00033880(h, m);
        sub_00034E00(h, hit->pos, &m[8], col);
        break;
    case 32:
        sub_000C75E0(o);
        break;
    case 34:
        if (st->coolA > 0.0f) return 0;
        st->coolA = 0.5f;
        break;
    case 35:
        if (st->coolB > 0.0f) return 0;
        st->coolB = 1.5f;
        break;
    default:
        return 0;
    }
    hp = _mm_sub_ss(_mm_load_ss(&ai->hp), _mm_load_ss(&hit->damage));
    _mm_store_ss(&ai->hp, hp);
    if (0.0f >= ai->hp) {
        b7c_w3FDAE0[st->slot] = 0;
        ai->hp = 0.0f;
        m1_AiGoto113040(o, ai, 5);
    }
    return 1;
}
