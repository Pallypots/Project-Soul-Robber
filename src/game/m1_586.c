/* Area m1, file 586: paired-actor reveal steps (0x00090B90). Names inferred. */
#include <stdint.h>
#include <xmmintrin.h>
#include "m1_seq.h"
#include "m1_pool150.h"

extern float a50_framesPerSecond;
void r2b_SetBit(int bit);
void r6e_ActorShow(M1Actor260 *a, int on);
int  aab_Attach36750(int id, int k);
void aab_Free33A40(int h);
void sub_00048AF0(int snd);
void sub_000A4010(M1Actor260 *a, int n);
void sub_000A5440(M1Actor260 *a);
void m1_BoneSway946F0(M1Actor260 *a, int mode);
void m1_RigSpin094B00(M1Actor260 *a);
int  sub_000A44C0(M1Actor260 *a);
void sub_000A41D0(M1Actor260 *a, int n);

/* 0x00090B90: one step of the reveal for actor a (state40), whose partner is
   the previous table entry a[-1]. 0: show/hide the pair by kind; 1: attach
   the model; 2: sound and sway, 2 s timer; 3: count down (kind 0x8D also
   runs a 0.5 s fuse that sets bit 0x2B3 or flags a[1]), then hide; 4: finish
   by kind. */
void m1_RevealStep90B90(M1Actor260 *a)
{
    int r;

    switch (a->state40) {
    case 0:
        switch (a->kind04) {
        case 0xC:
            aab_Hide1B3F0(a->id120);
            break;
        case 0x22:
            aab_Hide1B3F0(a->id120);
            r6e_ActorShow(a, 0);
            aab_Attach36750(a->id120, 0);
            sub_00048AF0(0x1B);
            a->flags00 = (a->flags00 & ~0x800) | 0x40;
            a->obj120->i10 |= 0xD;
            a->state40 = 4;
            return;
        case 9:
            sub_000A4010(a - 1, 3);
            r6e_ActorShow(a, 1);
            break;
        case 0x5B:
            sub_000A5440(a - 1);
            r6e_ActorShow(a, 1);
            break;
        default:
            r6e_ActorShow(a - 1, 0);
            r6e_ActorShow(a, 1);
            aab_Hide1B3F0(a[-1].id120);
            break;
        }
        break;
    case 1:
        a->flags00 |= 0x10000;
        a->h14C = aab_Attach36750(a->id120, 0);
        break;
    case 2:
        switch (a->kind04) {
        case 8: case 9: case 0xA: case 0xB: case 0x51: case 0xFC:
            sub_00048AF0(0x78);
            m1_BoneSway946F0(a, 0);
            break;
        case 0xC:
            sub_00048AF0(0x286);
            m1_BoneSway946F0(a, 2);
            break;
        case 0x14: case 0x16: case 0x18: case 0x97:
            sub_00048AF0(0x27E);
            m1_BoneSway946F0(a, 0);
            break;
        case 0x53:
            sub_00048AF0(0x78);
            m1_BoneSway946F0(a, 1);
            break;
        case 0x8F:
            sub_00048AF0(0x1B);
            m1_BoneSway946F0(a, 1);
            break;
        case 0x8D:
            a->f100 = (float)(a50_framesPerSecond * 0.5);
            /* fall through */
        default:
            sub_00048AF0(0x1B);
            m1_BoneSway946F0(a, 0);
            break;
        }
        a->f0C = a50_framesPerSecond + a50_framesPerSecond;
        break;
    case 3:
        m1_RigSpin094B00(a);
        if (a->kind04 == 0x8D) {
            a->f100 -= 1.0f;
            if (0.0f > a->f100) {
                r = sub_000A44C0(a);
                if (r == 5 || r == 7)
                    a[1].flags00 |= 0x80;
                else
                    r2b_SetBit(0x2B3);
            }
        }
        a->f0C -= 1.0f;
        if (0.0f > a->f0C) {
            aab_Hide1B3F0(a->id120);
            r6e_ActorShow(a, 0);
            aab_Free33A40(a->h14C);
            a->flags00 = (a->flags00 & ~0x800) | 0x40;
            a->obj120->i10 |= 0xD;
            break;
        }
        return;
    case 4:
        sub_000A41D0(a, -1);
        if (a->kind04 == 0x59) {
            r2b_SetBit(0xD1);
            return;
        }
        if (a->kind04 == 0x22) {
            a->f0C = _mm_cvtss_f32(_mm_mul_ss(_mm_set_ss(a50_framesPerSecond), _mm_set_ss(2.0f)));
            sub_000A41D0(a, 0x17);
            return;
        }
        if (a->kind04 == 0xFC) {
            a[-1].f0C = _mm_cvtss_f32(_mm_mul_ss(_mm_set_ss(a50_framesPerSecond), _mm_set_ss(2.0f)));
            sub_000A41D0(a - 1, 0x17);
        }
        return;
    }
    a->state40++;
}
