/* Area m1, file 599: swirl effect around the player (0x000C7E70). Names inferred. */
#include <stdint.h>

typedef struct M1SwirlMdl599 { uint8_t unk00[0xD0]; float colD0[4]; } M1SwirlMdl599;
typedef struct M1SwirlObj599 { uint8_t unk00[0x20]; M1SwirlMdl599 *mdl20; } M1SwirlObj599;
typedef struct M1Pl599 { uint8_t unk00[0x60]; float pos60[4]; } M1Pl599;
typedef struct M1Swirl599 {
    uint32_t flags00;          /* +0x00 bit 1 = done, bit 30 = fading */
    uint8_t  unk04[4];
    float    t08;              /* +0x08 frames in this phase */
    int32_t  level0C;          /* +0x0C */
    int32_t  state10;          /* +0x10 */
    float    spin14;           /* +0x14 spin per frame */
    float    pos18[4];         /* +0x18 follows the player */
    uint8_t  unk28[4];
    float    angle2C;          /* +0x2C */
    uint8_t  unk30[8];
    float    size38[3];        /* +0x38 x, y, z scale */
    uint8_t  unk44[4];
    float    grow48[3];        /* +0x48 scale change per frame */
    uint8_t  unk54[4];
    M1SwirlObj599 *obj58;      /* +0x58 */
} M1Swirl599;

extern M1Pl599 *g_playerObj;                 /* 0x00420E98 */
extern float    m1_frameUnits42C858;         /* 0x0042C858 frame time in 1/60 s units */
extern int32_t  m1_scene41FFE8;              /* 0x0041FFE8 current scene number */
extern float    m1_swirlSpin42002C;          /* 0x0042002C */
void sub_000F5D40(float *d, const float *s);
void r2b_ModelSetColor(M1SwirlObj599 *o, const float *c);

#define FU m1_frameUnits42C858
#define SPIN(p) (p)->spin14 = (1.0f - (float)(p)->level0C * 0.1f) * m1_swirlSpin42002C

/* shrink for 10 frames, then go to state n and report done */
#define SHRINK(p, n)                                        (p)->t08 += FU;                                         if (10.0f > (p)->t08) {                                     (p)->size38[0] += (p)->grow48[0] * FU;                  (p)->size38[2] += (p)->grow48[2] * FU;                  (p)->size38[1] += (p)->grow48[1] * FU;                  break;                                              }                                                       (p)->state10 = (n);                                     (p)->flags00 |= 2;                                      break

/* 0x000C7E70: one frame of the swirl that wraps the player. It grows (0/1,
   0x10/0x11, 0x20/0x21: rates by level, height for the first 30 or 24
   frames), then holds or, in scenes 0x3A/0x3B, keeps growing (2, 0x12),
   then shrinks for 10 frames and is done (3, 0x13, 0x22/0x23; level 2 and
   up fade the colour). It spins all the while, wrapped to +-pi. */
void m1_SwirlStepC7E70(M1Swirl599 *p)
{
    float r, f, a;
    int i;
    float c[4];

    sub_000F5D40(p->pos18, g_playerObj->pos60);
    switch (p->state10) {
    case 0:
        p->size38[2] = 0.01f;
        p->size38[1] = 0.01f;
        p->size38[0] = 0.01f;
        i = p->level0C;
        if (i < 2) {
            if (i == 0) {
                p->grow48[2] = 0.0166666675f;
                p->grow48[0] = 0.0166666675f;
                r = 0.04f;
            } else {
                p->grow48[2] = 0.0291666668f;
                p->grow48[0] = 0.0291666668f;
                r = 0.0333333351f;
            }
        } else {
            f = (float)i;
            p->grow48[2] = (f * 0.6f + 0.96f) * 0.0208333340f;
            p->grow48[0] = p->grow48[2];
            r = 0.0333333351f - f * 0.2f * 0.0333333351f;
        }
        p->grow48[1] = r;
        SPIN(p);
        p->state10 = 1;
        goto start;
    case 0x10:
        i = p->level0C;
        p->size38[1] = 0.01f;
        if (i < 2) {
            p->size38[2] = 0.01f;
            p->size38[1] = 0.01f;
            p->size38[0] = 0.01f;
            f = (float)(i + 1);
            p->grow48[2] = (f + 0.24f) * 0.0208333340f;
            p->grow48[0] = p->grow48[2];
            p->grow48[1] = 0.0466666669f - f * 0.2f * 0.0333333351f;
        } else {
            p->size38[2] = (float)(i - 1) * 3.0f;
            p->size38[0] = p->size38[2];
            p->grow48[1] = 0.0200000014f - (float)i * 0.12f * 0.0333333351f;
        }
        SPIN(p);
        p->state10 = 0x11;
    start:
        p->t08 = 0.0f;
        /* fall through */
    case 1:
    case 0x11:
        p->t08 += FU;
        if (48.0f > p->t08) {
            p->size38[0] += p->grow48[0] * FU;
            p->size38[2] += p->grow48[2] * FU;
            if (30.0f > p->t08)
                p->size38[1] += p->grow48[1] * FU;
            break;
        }
        if (p->level0C >= 2)
            p->flags00 |= 0x40000000;
        p->state10++;
        break;
    case 2:
        if (m1_scene41FFE8 == 0x3A || m1_scene41FFE8 == 0x3B) {
            p->size38[1] += FU * 0.0125f;
            if (p->level0C < 2) {
                p->size38[0] -= FU * 0.0125f;
                p->size38[2] -= FU * 0.0125f;
            } else {
                p->size38[0] += FU * 0.0125f;
                p->size38[2] += FU * 0.0125f;
            }
            break;
        }
        i = p->level0C;
        if (i < 2) {
            p->grow48[0] = p->size38[0] * 0.125f * -1.0f;
            p->grow48[2] = p->size38[2] * 0.125f * -1.0f;
            p->grow48[1] = 0.125f;
        } else {
            p->grow48[2] = ((float)i * 0.8f + 1.12f) * 0.025f;
            p->grow48[0] = p->grow48[2];
            p->grow48[1] = 0.0f;
        }
        p->t08 = 0.0f;
        p->state10 = 3;
        break;
    case 0x12:
        if (m1_scene41FFE8 == 0x3A || m1_scene41FFE8 == 0x3B) {
            if (p->level0C >= 2) {
                p->size38[0] -= FU * 0.0125f;
                p->size38[2] -= FU * 0.0125f;
            }
            break;
        }
        p->grow48[0] = p->size38[0] * 0.0625f * -1.0f;
        p->grow48[1] = 0.0625f;
        p->grow48[2] = p->size38[2] * 0.0625f * -1.0f;
        p->t08 = 0.0f;
        p->state10 = 0x13;
        break;
    case 0x20:
        p->size38[2] = 0.01f;
        p->size38[1] = 0.01f;
        p->size38[0] = 0.01f;
        f = (float)p->level0C;
        p->grow48[2] = (f * 1.2f + 4.0f) * 0.025f;
        p->grow48[0] = p->grow48[2];
        p->grow48[1] = 0.0416666679f - f * 0.2f * 0.0416666679f;
        p->t08 = 0.0f;
        p->state10 = 0x21;
        /* fall through */
    case 0x21:
        SPIN(p);
        p->t08 += FU;
        if (40.0f > p->t08) {
            p->size38[0] += p->grow48[0] * FU;
            p->size38[2] += p->grow48[2] * FU;
            if (24.0f > p->t08)
                p->size38[1] += p->grow48[1] * FU;
            break;
        }
        p->state10++;
        break;
    case 0x22:
        SPIN(p);
        if (m1_scene41FFE8 == 0x1F)
            break;
        p->grow48[0] = p->size38[0] * 0.1f * -1.0f;
        p->grow48[1] = 0.1f;
        p->grow48[2] = p->size38[2] * 0.1f * -1.0f;
        p->t08 = 0.0f;
        p->flags00 |= 0x40000000;
        p->state10 = 0x23;
        break;
    case 3:
        SHRINK(p, 4);
    case 0x13:
        SHRINK(p, 0x14);
    case 0x23:
        SHRINK(p, 0x24);
    }
    a = p->angle2C + p->spin14 * FU;
    p->angle2C = a;
    if (-3.14159274f > a || a > 3.14159274f) {
        if (-3.14159274f > a)
            a += 6.28318548f;
        else
            a -= 6.28318548f;
        p->angle2C = a;
    }
    if (p->flags00 & 0x40000000) {
        c[0] = 0.0f;
        c[1] = 0.0f;
        c[2] = 0.0f;
        c[3] = 0.0f;
        sub_000F5D40(c, p->obj58->mdl20->colD0);
        c[3] = c[3] * 0.6f;
        if (0.0f > c[3])
            c[3] = 0.0f;
        r2b_ModelSetColor(p->obj58, c);
    }
}
