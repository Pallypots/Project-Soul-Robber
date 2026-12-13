/* Area m1, file 604: actor state step with an anim-wait phase. Names inferred. */
#include <stdint.h>

typedef struct M1E604 { uint8_t unk00[4]; uint32_t flags4; } M1E604;
typedef struct M1S604 { uint8_t unk00[0x20]; uint32_t flags20; uint8_t unk24[0x58 - 0x24]; int32_t st58;
    uint8_t unk5C[0x278 - 0x5C]; M1E604 *ext278; } M1S604;
typedef struct M1O604 { uint8_t unk00[0x30]; void *anim30; } M1O604;
int  r2_PlayerOutOfReach(M1S604 *obj, void *self);      /* regargs: obj=EAX self=ESI */
void sub_0011F2B0(void *obj, int k, M1S604 *a);         /* regargs: obj=EDI k=EBX */
int  sub_000833E0(void *anim);                          /* animation finished */
int  sub_000ED780(void *o);

/* 0x00127A30: with flag 0x400 destroy the object (0xED780). Phase 0 waits
   for the animation to finish and moves to phase 1; phase 1 picks the next
   state: 0x2F (flag 0x20), 0x11 (player out of reach), 0xF (flag 0x80),
   else 7 or 0xC by flag 1 at +0x20 (calls 0x120820 with obj=EAX self=ESI,
   0x11F2B0 with obj=EDI k=EBX, written as ordinary parameters). */
void m1_AnimWait127A30(M1O604 *o, M1S604 *s)
{
    M1E604 *e = s->ext278;
    if (e->flags4 & 0x400) {
        sub_000ED780(o);
        return;
    }
    switch (s->st58) {
    case 0:
        if (!sub_000833E0(o->anim30))
            return;
        s->st58++;
        /* fall through */
    case 1:
        if (e->flags4 & 0x20) {
            sub_0011F2B0(o, 0x2F, s);
            return;
        }
        if (r2_PlayerOutOfReach(s, o)) {
            sub_0011F2B0(o, 0x11, s);
            return;
        }
        if ((int8_t)e->flags4 < 0) {
            sub_0011F2B0(o, 0xF, s);
            return;
        }
        sub_0011F2B0(o, (s->flags20 & 1) ? 7 : 0xC, s);
        return;
    }
}
