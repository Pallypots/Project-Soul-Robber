/* Area m1, file 595: partner chase sequence (0x00098460). Names inferred. */
#include <stdint.h>
#include "m1_seq.h"
#include "m1_pool150.h"

typedef struct M1Pl595 { uint8_t unk00[0x60]; float pos60[4]; } M1Pl595;
/* the argument slot doubles as the first result of 0xDFD40 */
typedef union M1Arg595 { M1Actor260 *a; int32_t i; } M1Arg595;

extern float    m1_frameRate42C85C;                /* 0x0042C85C frame time */
extern M1Pl595 *g_playerObj;                       /* 0x00420E98 */
float sub_00097F70(void);                          /* distance to the partner's goal */
float sub_001B2770(const float *a, const float *b); /* distance */
void  sub_000F5D40(void *dst, const void *src);    /* copy vec4 */
void  m1_FxAdd0C4DF0(void *o, int a, float s, int b, float r1, int c, float r2,
                     float *pos, float *v0, float *v1);
int   aab_Attach36750(void *o, int k);
void  aab_Free33A40(int h);
void  aab_Hide1B3F0(void *o);
void  sub_000DFD40(int *a, int *b);
void  sub_000A4010(M1Actor260 *a, int n);
int   sub_000A4180(M1Actor260 *a);                 /* nonzero when the motion is done */
void  sub_000A41D0(M1Actor260 *a, int n);
void  r6e_ActorShow(M1Actor260 *a, int on);
void  sub_000A5440(M1Actor260 *a);
int   sub_000CF6C0(void);

/* 0x00098460: one frame of a partner actor that follows the player. Bit
   0x400 jumps to 0x32. 0: near (within 120) -> 10, else 0x14. 10/11: every
   10 frames a puff (motion 1 and, between 2.2 and 1.1 frames left within 50
   units of the player, effect at its feet); 12: too far (140) -> 0x14, else
   back to 11. 0x14/0x15: wait until near again. 0x32-0x37: caught (motion 3,
   10-frame flash, event 0xE6 with result (6, 1) leads to 0x3C, then motions
   2 and 0, hide the next actor), 0x3C/0x3D: vanish. 99: remove. */
void m1_PartnerChase98460(M1Arg595 u)
{
    M1Actor260 *a = u.a;
    M1Actor260 *b;
    M1Pool150 *p;
    int k;
    float pos[4];
    float v1[4];
    float v0[4];

    pos[0] = 0.0f; pos[1] = 0.0f; pos[2] = 0.0f; pos[3] = 1.0f;
    v0[0] = 0.0f; v0[1] = 0.0f; v0[2] = 0.0f; v0[3] = 1.0f;
    v1[0] = 0.0f; v1[1] = 0.0f; v1[2] = 0.0f; v1[3] = 1.0f;
    p = a->obj120;
    if (a->flags00 & 0x400) {
        a->flags00 &= ~0x400;
        a->state40 = 0x32;
    }
    if (0.0f >= a->f100) {
        a->f100 = 10.0f;
    } else {
        a->f100 -= m1_frameRate42C85C;
        if (0.0f > a->f100)
            a->f100 = 0.0f;
    }
    switch (a->state40) {
    case 0:
        if (sub_00097F70() <= 120.0f)
            a->state40 = 10;
        else
            a->state40 = 0x14;
        a->flags11C &= ~0x1000;
        break;
    case 10:
        a->f100 = 10.0f;
        a->f104 = 0.0f;
        a->state40 = 0xB;
        /* fall through */
    case 11:
        a->f104 -= m1_frameRate42C85C;
        if (a->f100 > 4.0f && 0.0f >= a->f104) {
            a->f104 = 2.5f;
            a->h150 = aab_Attach36750(p, 0);
            sub_000A4010(a, 1);
        }
        if (2.2f >= a->f104 && a->f104 >= 1.1f
         && 50.0f >= sub_001B2770(g_playerObj->pos60, p->pos60)) {
            sub_000F5D40(pos, p->pos60);
            pos[1] -= 12.0f;
            m1_FxAdd0C4DF0(p, 0, 1.0f, 0, 12.0f, 0, 12.0f, pos, v1, v0);
        }
        if (4.0f >= a->f100 && 0.0f >= a->f104)
            a->state40++;
        break;
    case 12:
        if (sub_00097F70() >= 140.0f) {
    far:
            a->state40 = 0x14;
            break;
        }
        if (0.0f >= a->f100) {
            a->f104 = 0.0f;
            a->state40--;
        }
        break;
    case 20:
        a->state40 = 0x15;
        /* fall through */
    case 21:
        if (sub_00097F70() <= 120.0f)
            a->state40 = 10;
        break;
    case 50:
        sub_000A4010(a, 3);
        aab_Free33A40(a->h14C);
        a->f108 = 10.0f;
        a->flags00 |= 0x800;
        a->flags11C |= 0x1000;
        a->state40++;
        break;
    case 51:
        sub_000DFD40(&u.i, &k);
        if (u.i == 6 && k == 1 && sub_000D9A70(0xE6)) {
            a->state40 = 0x3C;
            break;
        }
        a->f108 -= m1_frameRate42C85C;
        if (0.0f >= a->f108) {
            a->flags00 &= ~0x800;
            a->state40++;
        }
        break;
    case 52:
        sub_000A4010(a, 2);
        a->state40++;
        break;
    case 53:
        if (sub_000A4180(a))
            a->state40++;
        break;
    case 54:
        sub_000A4010(a, 0);
        a->flags00 |= 0x80;
        a->obj120->i10 &= ~0xC;
        a->flags11C &= ~0x1000;
        b = a + 1;
        r6e_ActorShow(b, 0);
        sub_000A4010(b, 0);
        sub_000A41D0(b, -1);
        a->state40++;
        break;
    case 55:
        if (0.0f >= a->f100) {
            if (sub_00097F70() > 120.0f)
                goto far;
            a->state40 = 10;
        }
        break;
    case 60:
        sub_000A4010(a, 3);
        aab_Hide1B3F0(p);
        a->flags00 |= 0x30;
        a->spin90 = 0.0f;
        a->bounces94 = 0.0f;
        a->t98 = 0.0f;
        a->f9C = 1.0f;
        a->vA0[0] = 0.0f;
        a->vA0[1] = 0.0f;
        a->vA0[2] = 0.0f;
        a->vA0[3] = 1.0f;
        a->bounces94 = m1_frameRate42C85C * 5.0f;
        a->f108 = 3.0f;
        a->state40++;
        break;
    case 61:
        a->f108 -= m1_frameRate42C85C;
        if (0.0f >= a->f108) {
            sub_000A5440(a);
            b = a + 1;
            sub_000A4010(b, 0);
            sub_000A41D0(b, -1);
            sub_000A5440(b);
        }
        break;
    case 99:
        sub_000A5440(a);
        break;
    }
    if ((a->flags00 & 1) && a->state40) {
        if (sub_000CF6C0() == -1 || (a->flags11C & 0x1000))
            p->i10 |= 1;
        else
            p->i10 &= ~1;
    }
}
