/* Area m1, file 602: partner wave with a call-out sound (0x000990B0). Names inferred. */
#include <stdint.h>
#include "m1_seq.h"
#include "m1_pool150.h"

extern float      m1_frameRate42C85C;              /* 0x0042C85C frame time */
extern M1Pool150 *g_playerObj;                     /* 0x00420E98 */
void  sub_000A4010(M1Actor260 *a, int n);
int   sub_000A4180(M1Actor260 *a);                 /* nonzero when the motion is done */
void  sub_000A41D0(M1Actor260 *a, int n);
int   m1_SndPlayAt49700(int id, int r, int g, int b, const void *pos, int a, float size, int c);
void  sub_00048250(int h);                         /* stop a sound */
float sub_001B2730(const float *a, const float *b); /* distance */
void  sub_00097B20(float *v);
int   sub_000CF6C0(void);

/* timer f100 is in one of the two windows (20..15, 10..5) */
#define IN_WINDOW(t) ((20.0f >= (t) && (t) >= 15.0f) || (10.0f >= (t) && (t) >= 5.0f))

/* 0x000990B0: one frame of a partner that waves and calls out. Timer f100
   loops over 20; bit 0x400 jumps to 0x1E. 0: motion 0 -> 10: wait for a
   window -> 11: motion 1 -> 12: wait -> 13: motion 2, sound 0x2FE ->
   20: within 50 of the player run 0x97B20 twice (bit 0x40000); leave
   outside a window -> 21: motion 3, stop the sound -> 22: wait -> 23:
   motion 0, back to 10. 0x1E: motion 4, stop the sound, keep shown ->
   0x1F: wait -> 0x63: motion 5, stop. */
void m1_PartnerCall990B0(M1Actor260 *a)
{
    M1Pool150 *p;
    int i;
    float v[4];

    a->f100 -= m1_frameRate42C85C;
    p = a->obj120;
    if (0.0f > a->f100)
        a->f100 = 20.0f;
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
        if (IN_WINDOW(a->f100))
            a->state40 = 0xB;
        break;
    case 11:
        sub_000A4010(a, 1);
        a->state40++;
        break;
    case 13:
        sub_000A4010(a, 2);
        a->h154 = m1_SndPlayAt49700(0x2FE, 0x80, 0x80, 0x80, p->pos60, 1, 95.0f, 1);
        a->state40 = 0x14;
        break;
    case 20:
        if (!(50.0f < sub_001B2730(g_playerObj->pos60, p->pos60))) {
            a->flags11C &= ~0x40000;
            for (i = 2; i != 0; i--) {
                sub_00097B20(v);
                a->flags11C |= 0x40000;
            }
        }
        if (!IN_WINDOW(a->f100))
            a->state40++;
        break;
    case 21:
        sub_000A4010(a, 3);
        sub_00048250(a->h154);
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
        sub_00048250(a->h154);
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
    if ((a->flags00 & 1) && a->state40) {
        if (sub_000CF6C0() == -1 || (a->flags11C & 0x1000))
            p->i10 |= 1;
        else
            p->i10 &= ~1;
    }
}
