/* Area m1, file 619: rig idle with a random state (0x0012F4C0). Names inferred. */
#include <stdint.h>

typedef struct M1Rig619 {
    uint8_t  unk000[0xC];
    uint32_t flags0C;          /* +0x0C */
    uint8_t  unk010[0x164 - 0x10];
    float    q164[4];          /* +0x164 */
} M1Rig619;

typedef struct M1Step619 {
    uint8_t   unk000[0x278];
    M1Rig619 *rig278;
} M1Step619;

typedef struct M1Obj619 {
    uint8_t  unk00[0xC];
    uint32_t flags0C;
    uint32_t flags10;
} M1Obj619;

int32_t sub_001C7EE1(void);                                  /* rand */
int     sub_001456E0(void *o, void *h, int a, int b);        /* enter state */
void    sub_0001D4E0(void *o);

/* 0x0012F4C0: enter idle state 0x31 or 0x32 at random (restarting the
   object's animation when the state changed), reset the rig quaternion,
   and set the idle flags. A volatile copy of 0x32 keeps the two pushes
   (cl would fold the pick into 0x31 + bit). */
void m1_RigIdle12F4C0(M1Obj619 *o, M1Step619 *h)
{
    M1Rig619 *r = h->rig278;
    M1Rig619 *q;
    volatile int alt;
    alt = 0x32;
    if (sub_001456E0(o, h, (sub_001C7EE1() & 1) ? alt : 0x31, 0) == 1)
        sub_0001D4E0(o);
    q = h->rig278;
    q->q164[2] = 0.0f;
    q->q164[1] = 0.0f;
    q->q164[0] = 0.0f;
    q->q164[3] = 1.0f;
    o->flags0C &= 0xFFFFFF1F;
    o->flags10 |= 0x105;
    r->flags0C |= 4;
}
