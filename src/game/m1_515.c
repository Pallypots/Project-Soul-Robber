/* Area m1, file 515: grab reach test. Names inferred. */
#include <stdint.h>

typedef struct M1Slot515 { uint8_t unk00[0x70]; float pos70[4]; } M1Slot515;
typedef struct M1Held515 { uint8_t unk00[0x60]; float pos60[4]; uint8_t unk70[0x30]; float offA0; uint8_t unkA4[4];
    float offA8; uint8_t unkAC[8]; float offB4; } M1Held515;
typedef struct M1Grab515 {
    uint32_t flags00;
    int32_t kind04;
    uint8_t unk08[0x18];
    float reach20[3];
    float range2C[4];   /* radius, height (also the hand lift) */
    uint8_t unk3C[0xE4];
    M1Held515 *held120;
} M1Grab515;
typedef struct M1Tgt515 { uint8_t unk00[0x60]; float pos60[4]; uint8_t unk70[0x30]; float offA0[4]; float radB0, hB4; } M1Tgt515;

void  sub_000A21C0(M1Grab515 *o, M1Slot515 **slot);
void  sub_000F5D40(float *d, const float *s);
void  sub_001AD9F0(float *d, const float *a, const float *b);
float r4_DistanceXZ(const float *a, const float *b);
void  sub_001ADAF0(float *d, const float *a, const float *b);
int   sub_000A2890(const float *a, const float *pa, const float *b, const float *pb);
void  sub_000A2930(M1Grab515 *o, M1Tgt515 *t);

void  sub_000A22C0(M1Grab515 *o, M1Tgt515 *t);

/* 0xA13C0: place the held object's offset at the grab slot, then, when the target is
   within 50 of the slot, test the reach cylinder at the slot (+reach, 5 lower; kinds
   0x1B/0x1C keep the hand height) against the target's cylinder; on a hit nearer than
   the range take it (0xA2930 when it is below the hand, else 0xA22C0) and return 1;
   otherwise release (0xA22C0) and return 0. Stack args (o t). */
int m1_GrabReachA13C0(M1Grab515 *o, M1Tgt515 *t)
{
    M1Slot515 *slot = 0;
    float hand[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    float reach[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    float probe[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    float cyl[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    float tpos[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    float rng[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    sub_000A21C0(o, &slot);
    sub_000F5D40(hand, slot->pos70);
    sub_001AD9F0(hand, hand, o->held120->pos60);
    o->held120->offB4 = o->range2C[1] + hand[1];
    o->held120->offA0 = hand[0];
    o->held120->offA8 = hand[2];
    if (r4_DistanceXZ(slot->pos70, t->pos60) >= 50.0f) goto miss;
    sub_000F5D40(reach, slot->pos70);
    sub_000F5D40(hand, slot->pos70);
    reach[0] = o->reach20[0] + reach[0];
    reach[1] = o->reach20[1] + reach[1];
    reach[2] = o->reach20[2] + reach[2];
    sub_000F5D40(probe, reach);
    sub_000F5D40(rng, o->range2C);
    if (o->kind04 < 0x1B || o->kind04 > 0x1C) probe[1] -= -5.0f;
    reach[1] -= 5.0f;
    cyl[0] = t->radB0;
    cyl[1] = t->hB4;
    sub_001ADAF0(tpos, t->offA0, t->pos60);
    if (sub_000A2890(rng, reach, cyl, tpos) != 1) goto miss;
    if (!(rng[0] > r4_DistanceXZ(reach, tpos))) goto miss;
    if (hand[1] - -5.0f > tpos[1]) {
        sub_000A2930(o, t);
        return 1;
    }
    sub_000A22C0(o, t);
    return 1;
miss:
    sub_000A22C0(o, t);
    return 0;
}

/* 0xA1680: as 0xA13C0 for the second hand: no kind exception (the probe is lowered by
   1), and a hit below the hand is ignored (still 1) when flag 0x200 is set. Stack args
   (o t). */
int m1_GrabReachBA1680(M1Grab515 *o, M1Tgt515 *t)
{
    M1Slot515 *slot = 0;
    float hand[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    float reach[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    float probe[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    float cyl[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    float tpos[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    float rng[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    sub_000A21C0(o, &slot);
    sub_000F5D40(hand, slot->pos70);
    sub_001AD9F0(hand, hand, o->held120->pos60);
    o->held120->offB4 = o->range2C[1] + hand[1];
    o->held120->offA0 = hand[0];
    o->held120->offA8 = hand[2];
    if (r4_DistanceXZ(slot->pos70, t->pos60) >= 50.0f) goto miss;
    sub_000F5D40(reach, slot->pos70);
    sub_000F5D40(hand, slot->pos70);
    reach[0] = o->reach20[0] + reach[0];
    reach[1] = o->reach20[1] + reach[1];
    reach[2] = o->reach20[2] + reach[2];
    sub_000F5D40(probe, reach);
    sub_000F5D40(rng, o->range2C);
    probe[1] -= 1.0f;
    reach[1] -= 5.0f;
    cyl[0] = t->radB0;
    cyl[1] = t->hB4;
    sub_001ADAF0(tpos, t->offA0, t->pos60);
    if (sub_000A2890(rng, reach, cyl, tpos) != 1) goto miss;
    if (!(rng[0] > r4_DistanceXZ(reach, tpos))) goto miss;
    if (hand[1] - -5.0f > tpos[1]) {
        if (o->flags00 & 0x200) return 1;
        sub_000A2930(o, t);
        return 1;
    }
    sub_000A22C0(o, t);
    return 1;
miss:
    sub_000A22C0(o, t);
    return 0;
}

float sub_00082D70(const float *v);
void  sub_001AD7E0(float *out, const float *in);
void  sub_001ADBA0(float *d, const float *s, float k);

/* 0xA1C20: kind 0x38 uses 0xA1680. Otherwise, when the target is within 50 of the
   grab slot: a hit of the reach cylinder nearer than the range takes it as 0xA13C0
   does (return 1); failing that, if the raised probe cylinder overlaps the target,
   push the target out horizontally by the overlap, release (0xA22C0) and return 1;
   else release and return 0. Stack args (o t). */
int m1_GrabReachCA1C20(M1Grab515 *o, M1Tgt515 *t)
{
    M1Slot515 *slot = 0;
    float rng[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    float reach[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    float probe[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    float cyl[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    float tpos[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    float push[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    float hand[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    float len;
    if (o->kind04 == 0x38) return m1_GrabReachBA1680(o, t);
    sub_000A21C0(o, &slot);
    if (r4_DistanceXZ(slot->pos70, t->pos60) >= 50.0f) goto miss;
    sub_000F5D40(reach, slot->pos70);
    sub_000F5D40(hand, slot->pos70);
    reach[0] = o->reach20[0] + reach[0];
    reach[1] = o->reach20[1] + reach[1];
    reach[2] = o->reach20[2] + reach[2];
    sub_000F5D40(probe, reach);
    sub_000F5D40(rng, o->range2C);
    if (o->kind04 != 0x38) probe[1] -= -5.0f;
    else                   probe[1] -= 1.0f;
    reach[1] -= 5.0f;
    cyl[0] = t->radB0;
    cyl[1] = t->hB4;
    sub_001ADAF0(tpos, t->offA0, t->pos60);
    if (sub_000A2890(rng, reach, cyl, tpos) == 1 && rng[0] > r4_DistanceXZ(reach, tpos)) {
        if (hand[1] - -5.0f > tpos[1]) {
            sub_000A2930(o, t);
            return 1;
        }
        sub_000A22C0(o, t);
        return 1;
    }
    if (sub_000A2890(rng, probe, cyl, tpos) != 1) goto miss;
    sub_001AD9F0(push, tpos, probe);
    push[1] = 0.0f;
    len = sub_00082D70(push);
    sub_001AD7E0(push, push);
    sub_001ADBA0(push, push, cyl[0] + rng[0] - len);
    sub_001ADAF0(t->pos60, t->pos60, push);
    sub_000A22C0(o, t);
    return 1;
miss:
    sub_000A22C0(o, t);
    return 0;
}
