/* Area m1, file 640: hit message reaction (0x00171670). Names inferred. */
#include <stdint.h>

typedef struct M1Msg640 { int32_t kind00; uint8_t unk04[8]; float dmg0C; uint8_t unk10[0x10]; float pos20[4]; } M1Msg640;
typedef struct M1Own640 { uint8_t unk00[0x60]; float pos60[4]; } M1Own640;
typedef struct M1React640 {
    uint8_t  unk00[0x48];
    int32_t  id48;          /* +0x48 */
    uint32_t flags4C;       /* +0x4C */
    int32_t  state50;       /* +0x50 */
    int32_t  step54;        /* +0x54 */
    float    t58;           /* +0x58 */
    float    v5C[4];        /* +0x5C */
    int32_t  tier6C;        /* +0x6C */
    uint8_t  unk70[4];
    float    hp74;          /* +0x74 */
    float    hit78[4];      /* +0x78 */
} M1React640;
M1React640 *m1_EnemySlot1D960(M1Own640 *o, int kind);
void  sub_001ADB40(float *d, const float *s);
void  sub_000F5D40(void *d, const void *s);
/* regargs: r=ECX own=EDX kind=EAX */
void  m1_EvReact170D80(M1React640 *r, M1Own640 *own, int kind);
void  m1_SpawnPickupsA8ED0(int tier, float *pos, float *at, int c);
void  sub_00036750(M1Own640 *o, int v);
void  sub_000D9B30(int id);

/* 0x00171670: react to hit message m on owner own (component 0xB, which must
   exist): pick the reaction state for the message kind (3 most hits, 4 / 5
   two special kinds and 6 a pushed hit taking its vector, 2 or 3 by the
   current state, or a restart of the current one); unless the state is 2
   or unchanged, record the hit position and enter it, react, and for the
   damaging kinds drop pickups by tier, notify, take the damage and mark the
   first hit. Returns 1 when handled. */
int m1_HitReact171670(M1Own640 *own, M1Msg640 *m)
{
    M1React640 *r = m1_EnemySlot1D960(own, 0xB);
    int st, dmg, tier;
    if (!r)
        for (;;) ;
    if (r->state50 == 2)
        return 0;
    st = -1;
    dmg = 1;
    switch (m->kind00) {
    case 1: case 2: case 3: case 5: case 6: case 7: case 8: case 9: case 10:
    case 29: case 30: case 31: case 32: case 33: case 34: case 35: case 36:
        st = 3;
        break;
    case 11:
        if (r->state50 == 6)
            break;
        st = 3;
        break;
    case 12:
        st = (r->state50 != 6) + 2;
        break;
    case 13:
        r->step54 = 1;
        r->t58 = 0.0f;
        break;
    case 14:
        st = 4;
        dmg = 0;
        break;
    case 26:
        st = 5;
        dmg = 0;
        break;
    case 42:
        st = 6;
        sub_001ADB40(r->v5C, m->pos20);
        dmg = 0;
        break;
    default:
        return 0;
    }
    if (r->state50 == st)
        return 0;
    if (st >= 0) {
        sub_000F5D40(r->hit78, m->pos20);
        r->state50 = st;
        r->step54 = 0;
        r->t58 = 0.0f;
    }
    m1_EvReact170D80(r, own, m->kind00);
    if (dmg) {
        if (r->tier6C == 1)
            tier = 3;
        else if (r->tier6C == 2)
            tier = 6;
        else
            tier = 1;
        m1_SpawnPickupsA8ED0(tier, own->pos60, m->pos20, 0);
        sub_00036750(own, 2);
        r->hp74 -= m->dmg0C;
        if (!(r->flags4C & 1)) {
            r->flags4C |= 1;
            sub_000D9B30(r->id48);
        }
    }
    return 1;
}
