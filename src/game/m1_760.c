/* Area m1, file 760: first enemy type, hit reaction check (0x00126890) and event handler (0x0018B3A0). Names inferred.
   Types come from m1_enemy.h / m1_enemy1.h. */
#include <stdint.h>
#include "m1_enemy.h"
#include "m1_enemy1.h"

int   sub_0011EDE0(int idx, M1Actor *o);                    /* regargs: idx=EAX o=EBX */
void  sub_0011F2B0(M1Actor *o, int k, M1EnemyAi *e);        /* regargs: o=EDI k=EBX */
float sub_001B2770(const float *a, const float *b);         /* distance */

/* 0x00126890: flag 0x8000, or (unless flag 0x10000000) condition lists 0-2, go to
   move 0x11. Flag 0x1000 goes to move 1 (0x15 when the target is a held throwable
   body), then the distance to the target picks move 0x17 (AI bit 1 set, within 10)
   or 0x16 (within 20). */
void m1_HitCheck126890(M1Actor *o, M1EnemyAi *e)
{
    M1Enemy1State *s = (M1Enemy1State *)e->st;
    uint32_t f = s->aiFlags;
    volatile float d;
    volatile int hit;
    int k;

    hit = (int16_t)f < 0 ||
        (!(f & 0x10000000) &&
         (sub_0011EDE0(0, o) || sub_0011EDE0(1, o) || sub_0011EDE0(2, o)));
    if (hit) {                            /* volatile keeps the move-0x11 exit inline */
        sub_0011F2B0(o, 0x11, e);
        return;
    }
    if (s->aiFlags & 0x1000) {
        k = 1;
        if (e->targetKind == k && (e->target->drawFlags & k) && e->target->kind == 0xD)
            k = 0x15;
        sub_0011F2B0(o, k, e);
    }
    d = sub_001B2770(o->pos, e->target->pos);
    if (e->aiFlags & 1) {
        if (10.0f >= d) {
            sub_0011F2B0(o, 0x17, e);
            return;
        }
    } else if (20.0f >= d) {
        sub_0011F2B0(o, 0x16, e);
    }
}

typedef struct M1Mode761 { uint8_t _0[8]; uint32_t flags; } M1Mode761;
typedef struct M1St761 {
    uint8_t    _00[0x28];
    float      upSpeed;      /* +0x28 */
    uint8_t    _2C[0x4C - 0x2C];
    float      aim[4];       /* +0x4C */
    uint8_t    _5C[0x64 - 0x5C];
    int32_t    kind;         /* +0x64 */
    uint8_t    _68[0x74 - 0x68];
    M1Mode761 *mode;         /* +0x74 */
} M1St761;
typedef struct M1Ev761 { int32_t id; uint8_t _4[0x1C]; float pos[4]; } M1Ev761;

void m1_EnemyScale18A280b(float s, M1St761 *st, M1Actor *o);   /* 0x18A280 (scale in xmm0, st=ECX, o=EAX) */
int  r3c_SetMode189DA0b(M1Actor *o, M1St761 *st, int mode);
void r3d_Burst18A920b(M1Actor *o);                             /* regarg o=ESI */

/* Same sizing as 0x18A280; cl inlines it in the 0x1A/0x1C case of the original. */
static __forceinline void m1_Scale761(float s, M1St761 *st, M1Actor *o)
{
    st->upSpeed = s * -4.0f;
    o->colRadius = s * 5.0f;
    o->colHeight = s * -30.0f;
    o->colReach = s * 12.0f;
}

/* 0x0018B3A0: enemy event handler. 0xD bursts; 0xE clears mode flag 0x10000 and
   goes to mode 4; 0x1A/0x1C mark the body, resize it and go to mode 3 (setting the
   flag for kind 4); 0x10/0x11 (mode 5) and 0x12-0x15 (mode 7) resize with a doubled
   radius; 0x2A copies the event position as the aim and goes to mode 6. Returns 1
   when handled, 0 for 0xC and unknown events. */
int m1_EnemyEvent18B3A0(M1Actor *o, M1St761 *a, M1Ev761 *ev)
{
    M1Mode761 *m = a->mode;
    volatile float two = 2.0f;
    uint32_t f;
    int mode;

    switch (ev->id) {
    case 0xE:
        mode = 4;
        f = m->flags & ~0x10000u;
        goto store;
    case 0x1A:
    case 0x1C:
        o->drawFlags |= 0x20;
        m1_Scale761(o->scale, a, o);
        mode = 3;
        if (a->kind != 4)
            goto set;
        f = m->flags | 0x10000;
    store:
        m->flags = f;
    set:
        r3c_SetMode189DA0b(o, a, mode);
        return 1;
    case 0x10:
    case 0x11:
        mode = 5;
        goto scale;
    case 0xD:
        r3d_Burst18A920b(o);
        return 1;
    case 0x12:
    case 0x13:
    case 0x14:
    case 0x15:
        mode = 7;
    scale:
        m1_EnemyScale18A280b(o->scale, a, o);
        o->colRadius = o->colRadius * two;
        r3c_SetMode189DA0b(o, a, mode);
        return 1;
    case 0x2A:
        sub_000F5D40(a->aim, ev->pos);
        r3c_SetMode189DA0b(o, a, 6);
        return 1;
    case 0xC:
        return 0;
    }
    return 0;
}
