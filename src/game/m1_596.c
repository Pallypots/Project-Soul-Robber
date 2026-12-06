/* Area m1, file 596: screen wipe step and draw (0x000727E0). Names inferred. */
#include "m1.h"

typedef struct M1WipePt596 { float x, y; } M1WipePt596;
/* the argument slot doubles as the +1/-1 direction read by fild */
typedef union M1FadeArg596 { M1Fade *f; volatile int32_t dir; } M1FadeArg596;

extern float       m1_frameUnits42C858;        /* 0x0042C858 frame time in 1/60 s units */
extern M1WipePt596 m1_wipePts2DF318[10];       /* 0x002DF318 outline of the iris wipe */
uint32_t *sub_00072180(uint32_t *p, float x, float y, float w, float h, int z,
                       uint32_t c0, uint32_t c1, uint32_t c2, uint32_t c3);
uint32_t *sub_00072280(uint32_t *p, int a, int b, float x0, float y0, float x1, float y1,
                       int z, uint32_t c0, uint32_t c1, uint32_t c2);

#define WIPE_CLAMP(c)                                   \
    if ((int32_t)(c) < 0) (c) = 0;                      \
    else if ((c) > 0x80) (c) = 0x80

/* 0x000727E0: advance the screen wipe f (fading in for on == 1, out
   otherwise) and add its quad, or for mode 3 its ten-sided outline, to the
   draw list s. Modes 0-3 move the four corner alphas in different orders
   (all at once, by halves, diagonally, from the middle); each phase lasts
   128 / time frames and the wipe switches itself off at the end. Returns
   the new end of the list. */
uint32_t *m1_FadeDraw727E0(uint32_t *s, M1FadeArg596 u)
{
    M1Fade *f = u.f;
    uint32_t add;
    uint32_t c;
    int i, m;

    if (f->on != 0) {
        if (!(f->b5 & 1)) {
            if (f->on == 1) {
                add = 0;
                u.dir = 1;
            } else {
                add = 0x80;
                u.dir = -1;
            }
            switch (f->mode) {
            case 0:
                switch (f->b4) {
                case 0:
                    f->t08 = 128.0f / f->time;
                    f->b4++;
                    /* fall through */
                case 1:
                    f->t08 -= m1_frameUnits42C858;
                    f->col14[0] = (int)((float)u.dir * f->time * f->t08) + add;
                    WIPE_CLAMP(f->col14[0]);
                    c = f->col14[0] << 24;
                    f->col14[0] = c;
                    f->col14[1] = c;
                    f->col14[2] = c;
                    f->col14[3] = c;
                    goto done;
                }
                break;
            case 1:
                switch (f->b4) {
                case 0:
                    f->t08 = 128.0f / f->time;
                    f->b4++;
                    /* fall through */
                case 1:
                    f->t08 -= m1_frameUnits42C858;
                    f->col14[f->corner24[0]] = (int)((float)u.dir * f->t08 * f->time) + add;
                    WIPE_CLAMP(f->col14[f->corner24[0]]);
                    f->col14[f->corner24[0]] <<= 24;
                    f->col14[f->corner24[1]] = f->col14[f->corner24[0]];
                    f->col14[f->corner24[3]] = (-0x80 - add) << 24;
                    f->col14[f->corner24[2]] = f->col14[f->corner24[3]];
                    goto next;
                case 2:
                    f->t08 -= m1_frameUnits42C858;
                    f->col14[f->corner24[3]] = (int)((float)u.dir * f->time * f->t08) + add;
                    WIPE_CLAMP(f->col14[f->corner24[3]]);
                    f->col14[f->corner24[0]] = add << 24;
                    f->col14[f->corner24[1]] = f->col14[f->corner24[0]];
                    f->col14[f->corner24[3]] <<= 24;
                    f->col14[f->corner24[2]] = f->col14[f->corner24[3]];
                    goto done;
                }
                break;
            case 2:
                switch (f->b4) {
                case 0:
                    f->t08 = 128.0f / f->time;
                    f->b4++;
                    /* fall through */
                case 1:
                    f->t08 -= m1_frameUnits42C858;
                    f->col14[f->corner24[0]] = (int)((float)u.dir * f->t08 * f->time) + add;
                    WIPE_CLAMP(f->col14[f->corner24[0]]);
                    f->col14[f->corner24[2]] = ((f->col14[f->corner24[0]] >> 1) + ((0x80 - add) >> 1)) << 24;
                    f->col14[f->corner24[1]] = f->col14[f->corner24[2]];
                    f->col14[f->corner24[3]] = (-0x80 - add) << 24;
                    f->col14[f->corner24[0]] <<= 24;
                    goto next;
                case 2:
                    f->t08 -= m1_frameUnits42C858;
                    f->col14[f->corner24[3]] = (int)((float)u.dir * f->time * f->t08) + add;
                    WIPE_CLAMP(f->col14[f->corner24[3]]);
                    f->col14[f->corner24[2]] = ((f->col14[f->corner24[3]] >> 1) + (add >> 1)) << 24;
                    f->col14[f->corner24[1]] = f->col14[f->corner24[2]];
                    f->col14[f->corner24[3]] <<= 24;
                    f->col14[f->corner24[0]] = add << 24;
                    goto done;
                }
                break;
            case 3:
                switch (f->b4) {
                case 0:
                    f->t08 = 128.0f / f->time;
                    f->b4++;
                    /* fall through */
                case 1:
                    f->t08 -= m1_frameUnits42C858;
                    f->col14[f->corner24[0]] = (int)((float)u.dir * f->t08 * f->time) + add;
                    WIPE_CLAMP(f->col14[f->corner24[0]]);
                    f->col14[f->corner24[0]] <<= 24;
                    f->col14[f->corner24[1]] = (-0x80 - add) << 24;
                    if (0.0f >= f->t08) {
                        f->t08 = 128.0f / (f->time * 0.5f);
                        f->b4++;
                    }
                    break;
                case 2:
                    f->t08 -= m1_frameUnits42C858;
                    f->col14[f->corner24[1]] = (int)((f->time * 0.5f) * (float)u.dir * f->t08) + add;
                    WIPE_CLAMP(f->col14[f->corner24[1]]);
                    f->col14[f->corner24[0]] = add << 24;
                    f->col14[f->corner24[1]] <<= 24;
                    goto done;
                }
                break;
            }
            goto paint;
        next:
            if (0.0f >= f->t08) {
                f->t08 = 128.0f / f->time;
                f->b4++;
            }
            goto paint;
        done:
            if (0.0f >= f->t08) {
                f->on = 0;
                f->b4 = 0;
            }
        }
    paint:
        c = (int)(double)f->base10;
        f->col14[0] |= c;
        f->col14[1] |= c;
        f->col14[2] |= c;
        f->col14[3] |= c;
    }
    s = sub_00012300(s, 0x42, 0, 0x44, 0);
    m = (int16_t)f->mode;
    if (m < 0)
        return s;
    if (m > 2) {
        if (m == 3) {
            for (i = 0; i < 9; i++)
                s = sub_00072280(s, 0, 0, m1_wipePts2DF318[i].x, m1_wipePts2DF318[i].y,
                                 m1_wipePts2DF318[i + 1].x, m1_wipePts2DF318[i + 1].y,
                                 0, f->col14[0], f->col14[1], f->col14[1]);
            return sub_00072280(s, 0, 0, m1_wipePts2DF318[i].x, m1_wipePts2DF318[i].y,
                                m1_wipePts2DF318[0].x, m1_wipePts2DF318[0].y,
                                0, f->col14[0], f->col14[1], f->col14[1]);
        }
        return s;
    }
    return sub_00072180(s, -256.0f, -224.0f, 512.0f, 448.0f, 0,
                        f->col14[0], f->col14[1], f->col14[2], f->col14[3]);
}
