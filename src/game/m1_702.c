/* Area m1, file 702: actor step keyed on the current animation kind. Names inferred. */
#include <stdint.h>

typedef struct M1Anim608 { uint8_t unk00[8]; int32_t kind8; uint8_t unk0C[8]; void *h14; } M1Anim608;
typedef struct M1O608 { uint8_t unk00[0x30]; M1Anim608 *anim30; } M1O608;
typedef struct M1A608 { uint8_t unk00[0x68]; float t68; } M1A608;
typedef struct M1St608 { uint8_t unk00[0xE4]; int32_t sndE4; } M1St608;
M1St608 *sub_0001D960(void *o, int link);
uint32_t sub_001AEE90(void *a, int32_t z);
void sub_000F3DA0(void *o, int move, int a, int b);
void sub_000F3B30(void *o, int v);
void sub_0010D2B0(void *o, int v);                   /* regargs: o=EAX */
void sub_0010FD50(void *o);                          /* regargs: o=EAX */
void sub_00048250(int32_t h);

/* 0x00111A20: by the kind of the object's current animation: kind 0x12 -
   when its event bits (0x1AEE90) have bit 2 set, play move 2, raise event
   0x1AA and clear a->t68; kind 2 - once a->t68 reaches 1.5, stop the
   link-5 stepper's sound, set mode 5 and hand over to 0x10FD50.
   Register-argument callees are written as ordinary parameters. */
void m1_AnimKindStep111A20(M1O608 *o, M1A608 *a)
{
    M1Anim608 *an = o->anim30;
    M1St608 *st;
    switch (an->kind8) {
    case 2:
        if (!(a->t68 >= 1.5f))
            return;
        st = sub_0001D960(o, 5);
        if (st->sndE4 >= 0) {
            sub_00048250(st->sndE4);
            st->sndE4 = -1;
        }
        sub_000F3B30(o, 5);
        sub_0010FD50(o);
        return;
    case 0x12:
        if (sub_001AEE90(an->h14, 0) & 2) {
            sub_000F3DA0(o, 2, 0, 0);
            sub_0010D2B0(o, 0x1AA);
            a->t68 = 0.0f;
        }
        return;
    }
}
