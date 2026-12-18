/* Area m1, file 770: trail draw (0x000E7640). Names inferred.
   Each of the 32 trail records keeps the last eight positions of something
   moving. Draws one sprite per stored position (older ones fainter, all but the
   newest dimmed), then (unless paused) shifts the history along, dropping the
   oldest live point once the thing has stopped. Kinds 4 and 5 in modes 1 and 3
   also get a tag sprite above the newest point. */
#include <xmmintrin.h>
#include <stddef.h>
#include "m1_sprite.h"

typedef struct M1TrailPt770 { int32_t on; float x, y, z; } M1TrailPt770;
typedef struct M1Trail770 {
    uint8_t      flags;            /* +0x00 bit 0: in use */
    uint8_t      _01[3];
    int32_t      kind;             /* +0x04 */
    int32_t      mode;             /* +0x08 */
    uint8_t      _0c[0x14 - 0x0C];
    uint8_t      alpha;            /* +0x14 */
    uint8_t      _15[0x28 - 0x15];
    M1TrailPt770 pt[8];            /* +0x28 newest first */
    M1Sprite     spr;              /* +0xA8 */
} M1Trail770;                      /* 0x144 bytes */

extern M1Trail770 m1_snd3F1B5C[32];
extern M1Sprite   m1_trailTag3F5710;
int   sub_0019BE60(int flag);
void *m1_TextDraw017C00(void *dl, M1Sprite *s);
void  sub_00014E80(M1Sprite *s);
void  sub_000150B0(M1Sprite *s, int track);

void *m1_TrailDraw0E7640(void *dl)
{
    M1Trail770 *r;
    M1TrailPt770 *q, *volatile vq;      /* record addressed from its pt[6], as the original */
    M1TrailPt770 *p;
    volatile int off;                  /* byte offset of the record, counted down */
    int j, idx, k;
    float base, s;
    volatile uint32_t dim = 0xFFBFBFC0u;  /* 0x404040 - 0x808080, kept as the original's mask */
    M1TrailPt770 *dp, *sp;
    float *volatile xp;                /* walks pt[].x from the newest slot, as the original */

    for (off = 31 * sizeof(M1Trail770); off >= 0; off -= sizeof(M1Trail770)) {
        r = (M1Trail770 *)((uint8_t *)m1_snd3F1B5C + off);
        vq = &r->pt[6];
        if (!(r->flags & 1))
            continue;
        q = vq;
#define R ((M1Trail770 *)((uint8_t *)q - offsetof(M1Trail770, pt[6])))
        xp = &R->pt[7].x;
        for (j = 1, idx = 7; j <= 8; j++, idx--, xp -= 4) {
            p = (M1TrailPt770 *)((uint8_t *)xp - offsetof(M1TrailPt770, x));
            if (!p->on)
                continue;
            R->spr.x = p->x;
            R->spr.y = p->y;
            R->spr.sx = p->z;
            R->spr.sy = p->z;
            R->spr.color = ((uint32_t)(uint8_t)(int)(__int64)
                               _mm_cvtss_f32(_mm_mul_ss(_mm_mul_ss(_mm_cvtsi32_ss(_mm_setzero_ps(), j), _mm_set_ss(0.125f)),
                                                        _mm_cvtsi32_ss(_mm_setzero_ps(), R->alpha))) << 24)
                           + ((0u - (uint32_t)(idx != 0)) & dim) + 0x808080u;
            R->spr.blend80 = (idx != 0) + 1;
            dl = m1_TextDraw017C00(dl, &R->spr);
        }
        if (!sub_0019BE60(0x8000)) {
            sub_00014E80(&R->spr);
            if (R->pt[0].x == R->pt[1].x && R->pt[0].y == R->pt[1].y && R->pt[0].z == R->pt[1].z) {
                for (k = 7; k >= 1; k--)
                    if (R->pt[k].on == 1) {
                        ((M1Trail770 *)((uint8_t *)m1_snd3F1B5C + off))->pt[k].on = 0;
                        break;
                    }
            }
            dp = &R->pt[7];
            sp = &R->pt[6];
            **(M1TrailPt770 *volatile *)&dp = **(M1TrailPt770 *volatile *)&sp;
            dp = sp;
            sp = &R->pt[5];
            **(M1TrailPt770 *volatile *)&dp = **(M1TrailPt770 *volatile *)&sp;
            dp = sp;
            sp = &R->pt[4];
            **(M1TrailPt770 *volatile *)&dp = **(M1TrailPt770 *volatile *)&sp;
            dp = sp;
            sp = &R->pt[3];
            **(M1TrailPt770 *volatile *)&dp = **(M1TrailPt770 *volatile *)&sp;
            dp = sp;
            sp = &R->pt[2];
            **(M1TrailPt770 *volatile *)&dp = **(M1TrailPt770 *volatile *)&sp;
            dp = sp;
            sp = &R->pt[1];
            **(M1TrailPt770 *volatile *)&dp = **(M1TrailPt770 *volatile *)&sp;
            dp = sp;
            sp = &R->pt[0];
            **(M1TrailPt770 *volatile *)&dp = **(M1TrailPt770 *volatile *)&sp;
            dp = sp;
        }
        if ((R->kind == 4 || R->kind == 5) && (R->mode == 3 || R->mode == 1)) {
            m1_trailTag3F5710.x = R->pt[0].x + 32.0f;
            m1_trailTag3F5710.color = ((uint32_t)R->alpha << 24) + 0x808080;
            base = 128.0f;
            if (R->mode == 3) {
                m1_trailTag3F5710.y = R->pt[0].y - 64.0f - (base - (float)R->alpha) * 0.25f;
                s = (base - (float)R->alpha) * 0.0078125f + 1.0f;
                k = 7;
            } else {
                m1_trailTag3F5710.y = (base - (float)R->alpha) * 0.25f + (R->pt[0].y - 32.0f);
                s = 1.0f - (base - (float)R->alpha) * 0.00234375009f;
                k = 8;
            }
            m1_trailTag3F5710.sx = s;
            m1_trailTag3F5710.sy = s;
            sub_000150B0(&m1_trailTag3F5710, k);
            dl = m1_TextDraw017C00(dl, &m1_trailTag3F5710);
        }
    }
#undef R
    return dl;
}
