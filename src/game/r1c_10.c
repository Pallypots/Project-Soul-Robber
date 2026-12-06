/* Area r1c, file 10: health gauge draw (0x000229B0). Names inferred. */
#include <xmmintrin.h>
#include "r1c_hud.h"

int   sub_0019BE60(int mask);                      /* nonzero while held/paused */
int   sub_001C7EE1(void);                          /* CRT rand */
void  sub_000150B0(R1cSprite *s, int frame);
void *sub_00017C90(void *dl, R1cSprite *s);
void *sub_00017C00(void *dl, R1cSprite *s);
void *sub_00017AE0(void *dl, R1cSprite *s);
void  sub_00014E80(R1cSprite *s);
void  sub_00017DC0(void *dl);
void *sub_00017DD0(void);
int   sub_000184D0(R1cTrack *t);

/* 0x000229B0: draw the health gauge into display list dl: the bar (length from max
   health, shaking in mode 5), the extra end pieces in mode 6, then one pip per two health
   points coloured by the health ratio (shaking at 20% or less), the last odd pip as a
   half pip or the cap; then run the pips' and the cap's pop tracks. Returns dl. */
void *r1c_DrawGauge(void *dl)
{
    float fx, fy, r;
    int16_t sx, sy;
    int i, n, half, frame;
    uint32_t color;
    R1cSprite *p;
    int16_t *py;              /* points at a pip offset's y; x is the slot before */
    void *e;

    if (!(r1c_hud37C4F8.flags48 & 1))
        return dl;
    fx = (float)(r1c_hud37C4F8.baseX - r1c_hud37C4F8.shake);
    fy = (float)(r1c_hud37C4F8.baseY - r1c_hud37C4F8.shake / 8);
    if (!sub_0019BE60(0x8000) && r1c_hud37C4F8.mode == 5) {
        fx += (float)(sub_001C7EE1() % 3 - 1);
        fy += (float)(sub_001C7EE1() % 3 - 1);
    }
    r1c_hud37C4F8.bar.x = (float)r1c_hud37C4F8.barX + fx;
    r1c_hud37C4F8.bar.y = (float)r1c_hud37C4F8.barY + fy;
    n = (uint16_t)(r1c_hud37C4F8.hpMax / 2 - 5);
    for (i = 0; i <= n; i++) {
        sub_000150B0(&r1c_hud37C4F8.bar, i);
        dl = sub_00017C90(dl, &r1c_hud37C4F8.bar);
    }
    if (r1c_hud37C4F8.mode == 6) {
        sub_000150B0(&r1c_hud37C4F8.bar, n + 1);
        e = sub_00017C90(dl, &r1c_hud37C4F8.bar);
        if (r1c_hud37C4F8.hpMax < 0x1C) {
            sub_000150B0(&r1c_hud37C4F8.bar, n + 0xC);
            e = sub_00017C90(e, &r1c_hud37C4F8.bar);
        }
        r1c_hud37C4F8.bar.color = (r1c_hud37C4F8.alpha << 24) + 0xFFFFFF;
        r1c_hud37C4F8.bar.mode = 2;
        sub_000150B0(&r1c_hud37C4F8.bar, n + 1);
        dl = sub_00017C90(e, &r1c_hud37C4F8.bar);
        if (r1c_hud37C4F8.hpMax < 0x1C) {
            sub_000150B0(&r1c_hud37C4F8.bar, n + 0xC);
            dl = sub_00017C90(dl, &r1c_hud37C4F8.bar);
        }
        r1c_hud37C4F8.bar.color = 0x80808080;
        r1c_hud37C4F8.bar.mode = 4;
    } else if (r1c_hud37C4F8.hpMax < 0x1E) {
        sub_000150B0(&r1c_hud37C4F8.bar, n + 0xB);
        dl = sub_00017C90(dl, &r1c_hud37C4F8.bar);
    }
    half = (r1c_hud37C4F8.hp + 1) / 2;
    sy = 0;
    sx = 0;
    p = r1c_hud37C4F8.pip;
    py = &r1c_hud37C4F8.pips[0].y;
    for (i = 0; i < half; i++, py += 2, p++) {
        r = (float)r1c_hud37C4F8.hp / (float)r1c_hud37C4F8.hpMax;
        if (0.2f >= r) {
            color = 0x80203060;
            if (!sub_0019BE60(0x8000)) {
                sx = (int16_t)(sub_001C7EE1() % 3 - 1);
                sy = (int16_t)(sub_001C7EE1() % 3 - 1);
            }
        } else if (0.33f > r) {
            color = 0x80203060;
        } else {
            color = 0x80606078;
            if (!(0.66f > r))
                color = 0x80808080;
        }
        p->x = (float)py[-1] + (float)sx + fx;
        p->y = (float)*py + (float)sy + fy;
        p->color = color;
        if (i != half - 1) {
            frame = 1;
            p->sy = 1.0f;
            p->sx = 1.0f;
        } else if (r1c_hud37C4F8.hp & 1) {
            frame = 2;
        } else {
            r1c_hud37C4F8.cap.x = p->x;
            r1c_hud37C4F8.cap.y = p->y;
            frame = 0;
            r1c_hud37C4F8.cap.sy = p->sx;
            r1c_hud37C4F8.cap.sx = p->sx;
            r1c_hud37C4F8.cap.color = color;
            dl = sub_00017C00(dl, &r1c_hud37C4F8.cap);
            sub_00014E80(&r1c_hud37C4F8.cap);
        }
        sub_000150B0(p, frame);
        dl = sub_00017AE0(dl, p);
        sub_00014E80(p);
    }
    if (r1c_hud37C4F8.popMask) {
        sub_00017DC0(dl);
        for (i = 0; i < (r1c_hud37C4F8.hp + 1) / 2; i++) {
            if (r1c_hud37C4F8.popMask & (1 << i)) {
                r1c_hud37C4F8.pipTrk[i].x = (int16_t)_mm_cvtt_ss2si(_mm_set_ss(r1c_hud37C4F8.pip[i].x));
                r1c_hud37C4F8.pipTrk[i].y = (int16_t)_mm_cvtt_ss2si(_mm_set_ss(r1c_hud37C4F8.pip[i].y));
                if (sub_000184D0(&r1c_hud37C4F8.pipTrk[i]))
                    r1c_hud37C4F8.popMask &= ~(1 << i);
            }
        }
        dl = sub_00017DD0();
    }
    if (r1c_hud37C4F8.popCap) {
        sub_00017DC0(dl);
        if (sub_000184D0(&r1c_hud37C4F8.capTrk))
            r1c_hud37C4F8.popCap = 0;
        dl = sub_00017DD0();
    }
    return dl;
}
