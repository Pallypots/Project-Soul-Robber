/* Area m1, file 620: enter the rise state with queued reactions (0x00187B90). Names inferred. */
#include <stdint.h>

typedef struct M1Rig620 {
    uint8_t  unk00[0x18];
    uint32_t flags18;          /* +0x18 0x20000, 0x40: queued reactions */
    uint8_t  unk1C[0x20 - 0x1C];
    float    q20[4];           /* +0x20 */
} M1Rig620;

typedef struct M1Step620 {
    uint8_t   unk000[0x20];
    uint32_t  flags20;         /* +0x20 bit 0: alternate state */
    uint8_t   unk024[0x278 - 0x24];
    M1Rig620 *rig278;
} M1Step620;

typedef struct M1Obj620 {
    uint8_t  unk00[0x10];
    uint32_t flags10;
} M1Obj620;

typedef struct M1Cmd620 {
    uint8_t unk00[0x10];
    float   f10, f14, f18, f1C;
} M1Cmd620;

extern float m1_frameRate42C85C;                 /* 0x0042C85C */
int       sub_001456E0(void *o, void *h, int a, int b);   /* enter state */
M1Cmd620 *sub_00113400(void *h, int k);          /* queue a command */
void      sub_00036750(void *o, int a);

/* 0x00187B90: enter state 0x30 (0x31 with the step's flag), turn the rig
   toward -100 * frameRate, then run a queued reaction: 0x20000 starts
   command 7, else 0x40 starts command 6; with neither, 0x00036750.
   A volatile copy of 0x31 keeps the two pushes (cl would fold the pick). */
void m1_Rise187B90(M1Obj620 *o, M1Step620 *h)
{
    M1Rig620 *r = h->rig278;
    M1Rig620 *q;
    M1Cmd620 *c;
    volatile int alt;
    alt = 0x31;
    sub_001456E0(o, h, (h->flags20 & 1) ? alt : 0x30, 0);
    q = h->rig278;
    q->q20[2] = 0.0f - m1_frameRate42C85C * 0.0f;
    q->q20[1] = m1_frameRate42C85C * -100.0f;
    q->q20[0] = 0.0f;
    q->q20[3] = 1.0f;
    r->flags18 |= 0x820;
    if (r->flags18 & 0x20000) {
        r->flags18 &= ~0x20000u;
        o->flags10 |= 4;
        c = sub_00113400(h, 7);
        c->f10 = 0.0833333358f;
        c->f14 = 0.0f;
        c->f18 = 0.0f;
        c->f1C = 0.0f;
    }
    if (r->flags18 & 0x40) {
        r->flags18 &= ~0x40u;
        o->flags10 |= 4;
        c = sub_00113400(h, 6);
        c->f10 = 0.3f;
        c->f14 = 0.0f;
        c->f18 = 0.0f;
        c->f1C = 0.0f;
        return;
    }
    sub_00036750(o, 1);
}
