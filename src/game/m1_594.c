/* Area m1, file 594: partner wave sequence (0x00095660). Names inferred. */
#include <stdint.h>
#include "m1_seq.h"
#include "m1_pool150.h"

extern float m1_frameRate42C85C;                   /* 0x0042C85C frame time */
void  sub_000A4010(M1Actor260 *a, int n);
int   sub_000A4180(M1Actor260 *a);                 /* nonzero when the motion is done */
void  sub_000A41D0(M1Actor260 *a, int n);
int   sub_000A57C0(int id, float *pos, float *rot); /* spawn effect, -1 on failure */
void  sub_000A43C0(int slot, int v);
int   sub_000CF6C0(void);
float sub_00145B60(void *p);
void  sub_000F5D40(void *dst, const void *src);    /* copy vec4 */

/* 0x00095660: one frame of a partner actor's wave. Timer f100 loops over 20;
   bit 0x400 jumps to step 0x1E. 0: motion 0, wait 20 -> 10: at 2.5 -> 11:
   motion 1 -> 12: wait -> 13: motion 2, effect 0xBC at the partner's
   position (slot 0x26), 2 frames -> 20 -> 21: motion 3 -> 22: wait -> 23:
   motion 0, back to 10. 0x1E: motion 4, keep shown -> 0x1F: wait -> 0x63:
   motion 5, stop. While bit 0 is set and a step runs, the partner is shown
   unless the stats event flag is -1 or bit 0x1000 is set. */
void m1_PartnerWave95660(M1Actor260 *a)
{
    M1Pool150 *p = a->obj120;
    float rot[4];
    float pos[4];
    volatile int n;
    int h;

    a->f100 -= m1_frameRate42C85C;
    if (0.0f > a->f100)
        a->f100 = 20.0f;
    a->f104 -= m1_frameRate42C85C;
    if (a->flags00 & 0x400) {
        a->flags00 &= ~0x400;
        a->state40 = 0x1E;
    }
    switch (a->state40) {
    case 0:
        sub_000A4010(a, 0);
        a->f100 = 20.0f;
        a->state40 = 10;
        break;
    case 10:
        if (!(2.5f >= a->f100))
            goto tail;
        if (!(a->f100 > 2.5f - m1_frameRate42C85C))
            goto tail;
        a->state40 = 0xB;
        goto tail;
    case 11:
        n = 1;
        goto motion;
    case 13:
        sub_000A4010(a, 2);
        a->f104 = 2.0f;
        sub_000F5D40(pos, p->pos60);
        rot[0] = 0.0f;
        rot[1] = 0.0f;
        rot[2] = 0.0f;
        rot[3] = 1.0f;
        rot[1] = sub_00145B60((uint8_t *)p->rig20 + 0x20);
        h = sub_000A57C0(0xBC, pos, rot);
        if (h != -1)
            sub_000A43C0(h, 0x26);
        a->state40 = 0x14;
        break;
    case 20:
        if (0.0f >= a->f104)
            a->state40 = 0x15;
        break;
    case 21:
        n = 3;
    motion:
        sub_000A4010(a, n);
        a->state40++;
        break;
    case 12:
    case 22:
        if (sub_000A4180(a))
            a->state40++;
        break;
    case 23:
        sub_000A4010(a, 0);
        a->state40 = 10;
        break;
    case 30:
        sub_000A4010(a, 4);
        a->flags11C |= 0x1000;
        a->state40++;
        break;
    case 31:
        if (sub_000A4180(a))
            a->state40 = 0x63;
        break;
    case 99:
        sub_000A4010(a, 5);
        sub_000A41D0(a, -1);
        break;
    }
tail:
    if ((a->flags00 & 1) && a->state40) {
        if (sub_000CF6C0() == -1 || (a->flags11C & 0x1000))
            p->i10 |= 1;
        else
            p->i10 &= ~1;
    }
}
