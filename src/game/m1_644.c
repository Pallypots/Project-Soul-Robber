/* Area m1, file 644: damage message (0x00120A90). Names inferred. */
#include <stdint.h>

typedef struct M1Msg644 { int32_t kind00; uint8_t unk04[8]; float dmg0C; uint8_t unk10[0x20]; } M1Msg644;   /* 0x30 */
typedef struct M1DmgW644 {
    uint8_t  unk000[4];
    uint32_t flags04;       /* +0x04 */
    uint8_t  unk008[0x80 - 8];
    float    f80;           /* +0x80 */
    float    hits84;        /* +0x84 */
    uint8_t  unk088[4];
    float    f8C, f90;      /* +0x8C, +0x90 */
    uint8_t  unk094[0x348 - 0x94];
    M1Msg644 last348;       /* +0x348 */
} M1DmgW644;
typedef struct M1DmgActor644 { uint8_t unk000[0x50]; int32_t state50; uint8_t unk054[0x274 - 0x54]; float hp274; M1DmgW644 *w278; } M1DmgActor644;
typedef struct M1DmgObj644 { uint8_t unk00[0x10]; uint32_t flags10; } M1DmgObj644;
/* regargs: o=EBX */
int  m1_HitReaction11E020(M1DmgActor644 *o);
int  m1_KindFlag146030(int k);
/* regargs: id=EAX (0x11F2B0 move in EBX); ordinary parameters here */
void m1_Signal11FBC0(int id, M1DmgObj644 *self, int ev, int a, int b, int pa, int pb);
/* regargs: obj=EDI k=EBX */
void sub_0011F2B0(void *obj, int k, M1DmgActor644 *a);

/* 0x00120A90: damage message m for object e with actor a: ignored once e
   is dead (flag 8) or a's dying flag 0x20 is set, in state 0x35, or for kind
   0x24 while flag 0x40000 is set. Otherwise keep the message, take the damage
   (at zero: dead and dying), pick the reaction, signal the group once
   (flag 0x2000) and either count a plain hit (state 0x19) or enter the
   reaction state. Returns 1 for a kind 0x146030 accepts, -1 otherwise. */
int m1_DamageMsg120A90(M1DmgObj644 *e, M1DmgActor644 *a, M1Msg644 *m)
{
    M1DmgW644 *w = a->w278;
    int r, res;

    if (e->flags10 & 8)
        return 0;
    if (w->flags04 & 0x20)
        return 0;
    if (a->state50 == 0x35)
        return 0;
    if (m->kind00 == 0x24 && (w->flags04 & 0x40000))
        return 0;
    w->last348 = *m;
    a->hp274 -= w->last348.dmg0C;
    if (a->hp274 <= 0.0f) {
        a->hp274 = 0.0f;
        e->flags10 |= 8;
        w->flags04 |= 0x20;
    }
    r = m1_HitReaction11E020(a);
    res = m1_KindFlag146030(w->last348.kind00) == 1 ? 1 : -1;
    if (w->flags04 & 0x2000) {
        w->flags04 &= ~0x2000u;
        m1_Signal11FBC0(5, e, 6, 0, 0, 0, 0);
        m1_Signal11FBC0(0xF, e, 6, 0, 0, 0, 0);
    }
    if (r == 0x19) {
        if (w->last348.dmg0C > 0.0f)
            w->hits84 += 1.0f;
    } else {
        w->f80 = 0.0f;
        w->f8C = 0.0f;
        w->f90 = 0.0f;
        sub_0011F2B0(e, r, a);
    }
    return res;
}
