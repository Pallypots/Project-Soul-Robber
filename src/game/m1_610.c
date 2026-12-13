/* Area m1, file 610: body flag update on a hit message. Names inferred. */
#include <stdint.h>

typedef struct M1E610 { uint8_t unk00[0x38]; void *p38; uint8_t unk3C[4]; uint32_t f40; } M1E610;
typedef struct M1S610 { uint8_t unk00[0x20]; uint8_t b20; uint8_t unk21[0x278 - 0x21]; M1E610 *ext278; } M1S610;
typedef struct M1O610 { uint8_t unk00[4]; int32_t kind4; int32_t sub8; uint8_t f0C; } M1O610;
M1S610 *sub_0001D960(void *o, int link);
void sub_0015A270(void *obj, int st, M1S610 *act);       /* regargs: act=ESI */

/* 0x0015A490: for a live kind-2/6 object with a link-4 stepper: messages
   0, 1 and 3 clear flag 0x1000; without flag 0x200, message 1 sets flag
   0x400 unless bit 1 at +0x20; with flag 0x200 and a target, message 1
   goes to state 0x15 unless bit 1 at +0x20; messages 2, 4 and others above
   4 hang. */
void m1_BodyMsg15A490(M1O610 *o, unsigned k)
{
    M1S610 *s;
    M1E610 *e;
    uint32_t f;
    if (o == 0 || !(o->f0C & 1) || o->kind4 != 2 || o->sub8 != 6)
        return;
    s = sub_0001D960(o, 4);
    if (s == 0)
        return;
    e = s->ext278;
    if (k == 3 || k == 0 || k == 1)
        e->f40 &= ~0x1000;
    f = e->f40;
    if (!(f & 0x200)) {
        if (k == 1 && !(s->b20 & 1))
            e->f40 = f | 0x400;
        return;
    }
    if (e->p38 == 0)
        return;
    switch (k) {
    case 0:
    case 3:
        return;
    case 1:
        if (s->b20 & 1)
            return;
        sub_0015A270(o, 0x15, s);
        *(volatile uint32_t *)&e->f40 = e->f40;
        return;
    case 2:
    case 4:
        for (;;) ;
    default:
        for (;;) ;
    }
}
