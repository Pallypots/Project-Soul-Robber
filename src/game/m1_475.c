/* Area m1, file 475: message window step (0x3FCE0). Names inferred. */
#include "m1_msgwin.h"

extern float     a50_frameUnits;          /* 0x42C858 */
extern uint32_t *m1_padMasks2C4AE8;       /* [0] accept, [1] cancel buttons */
extern uint32_t  rbk_g42CA38;             /* buttons pressed this frame */
extern uint32_t  r4e_g42CA3C;             /* buttons repeating */
extern uint32_t  m1_padRep42CA50;         /* stick repeat */
int  a60_MovieState(void);
int  r6c_TextCount(const char *s);
void sub_00048AF0(int snd);
void r6c_TextNextPage(M1Text *t);
void r1_FaderReset(void);
void sub_0003FC10(M1MsgWin *w);
void a60_FlagBit8(M1Text *t, int v);

/* 0x3FCE0: run the message window: type the page out (faster while a button is held),
   then wait, moving the choice cursor and taking accept/cancel (with sounds), or count down
   the auto-advance; then turn the page, closing the window at the end of the text.
   Returns 0 when there is nothing (more) to show. */
int sub_0003FCE0(M1MsgWin *w) {
    M1Text *t = w->text;
    uint32_t up, dn, f;
    int32_t n;
    float v;
    if (a60_MovieState() || !t || !t->buf[t->pos])
        return 0;
    switch (w->state) {
    case 1:
    case 4:
        if (w->flags & 1) {
            v = w->speed * a50_frameUnits + t->shown;
            t->shown = v;
            if ((w->flags & 2) && v > 5.0f &&
                (((m1_padMasks2C4AE8[1] | m1_padMasks2C4AE8[0]) & rbk_g42CA38) || w->state == 4)) {
                t->shown = w->speed * a50_frameUnits * 3.0f + v;
                w->state = 4;
            }
            if (t->shown < (float)(uint32_t)r6c_TextCount(&t->buf[t->pos]))
                return 1;
            t->shown = -1.0f;
        }
        w->state = 2;
        return 1;
    case 2:
        f = w->flags;
        if (f & 2) {
            if (f & 0x20) {
                up = 0x4000;
                dn = 0x1000;
            } else {
                up = 0x2000;
                dn = 0x8000;
            }
            if ((up & r4e_g42CA3C) || (up & m1_padRep42CA50)) {
                if (++t->sel >= (n = t->count))
                    t->sel = 0;
            } else if ((dn & r4e_g42CA3C) || (dn & m1_padRep42CA50)) {
                if (--t->sel < 0)
                    t->sel = t->count - 1;
                n = t->count;
            } else
                goto pick;
            if (n > 0 && (w->flags & 0x40))
                sub_00048AF0(0);
        pick:
            if (m1_padMasks2C4AE8[0] & rbk_g42CA38) {
                w->state = 3;
                w->choice = t->sel + 1;
                if (t->count > 0 && (w->flags & 0x40))
                    sub_00048AF0(1);
            } else if ((m1_padMasks2C4AE8[1] & rbk_g42CA38) && !(w->flags & 4)) {
                w->choice = 0;
                w->state = 3;
                if (t->count > 0 && (w->flags & 0x40))
                    sub_00048AF0(2);
            }
        }
        if (w->delay > 0.0f) {
            v = w->wait - 0.016666668f;
            w->wait = v;
            if (!(0.0f >= v))
                return 1;
            w->wait = w->delay;
            w->state = 3;
        }
        return 1;
    case 3:
        r6c_TextNextPage(t);
        r1_FaderReset();
        if (!(w->flags & 1))
            t->shown = -1.0f;
        if (!t->buf[t->pos]) {
            sub_0003FC10(w);
            return 0;
        }
        if (w->flags & 2)
            a60_FlagBit8(t, 1);
        w->state = 1;
        return 1;
    }
    return 1;
}
