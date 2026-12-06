/* Area b10: screen sequence (b10_5). Names inferred. */
#include "b10.h"
#include <xmmintrin.h>
#define B10_FTOI(x) _mm_cvtt_ss2si(_mm_set_ss(x))

int   acb_GetBoss50(B10Pos *o);
void  acb_SetBoss50(B10Pos *o, int v);
void  r2d_PlayerPlace(void *stats, float *v);
void  m1_ListAdd0192B0(void *list, void *o);
void  sub_0017E4B0(void);
void  b10_ScrApply(int id);
void  sub_00104FC0(void);
void  sub_00101E50(void);
void  sub_00101C60(void);
void  sub_00102AC0(void);
void  sub_001051D0(void);
void  sub_00101EE0(void);
float r2c_DistTo(B10Pos *o, void *target, float step);
void  sub_000CF0D0(void);
void  a1b_SetPair(int frames, float v);
extern uint8_t aa0_enabled413142;
void  acb_Clear3F0A78(void);
void  sub_000CFF90(void *stats, int a, int b);
void  r2_ClampToCenter(B10Pos *o);          /* regarg o=EAX */
void  r1c_FxCtlSetRate(B10Pos *o, int rate);
extern uint8_t m1_snd3E1270[];
extern float   b10_vec278DC8[4], b10_vec278DB8[4];
extern float   aec_fps42C964, a50_frameUnits;

/* 0x00105A10: step the screen's sequence for object o (step from 0x000F3B50): 0 places o and the
   player, aims at o, registers o and goes to step 4; 4 waits for the game flag, applies screen 2
   and goes to step 2; 2 runs the screen state and its helpers; 3 aims at o, turns it toward the
   player and runs the timed intro (0.4: start, 3.3: phase 2; rumbles at 1.083 and 4.316; fade
   colour from the timer; at 7.7 go to step 5 and reset). Always keeps o centred and sets its rate. */
void b10_ScrSeq105A10(B10Pos *o)
{
    B10Scr *s = b10_scr;
    B10Scr *t = s;
    float *p = o->pos60;
    float v[4];
    float f;
    float *c;

    sub_000F5D40(s->v198, p);
    switch (acb_GetBoss50(o)) {
    case 0:
        sub_000F5D40(p, b10_vec278DC8);
        sub_000F5D40(v, b10_vec278DB8);
        r2d_PlayerPlace(&g_stats, v);
        sub_000CF330(&g_stats, p, 1.0f);
        m1_ListAdd0192B0(m1_snd3E1270, o);
        sub_0017E4B0();
        acb_SetBoss50(o, 4);
        break;
    case 4:
        if (*(int32_t *)((uint8_t *)sub_000E0770() + 0x324)) {
            b10_ScrApply(2);
            acb_SetBoss50(o, 2);
        }
        break;
    case 2:
        sub_00104FC0();
        sub_000F3CD0(o, t);
        if (b10_scr->i6C != 0xB)
            b10_scr->res8C->f64 += 34.0f / aec_fps42C964;
        sub_00101E50();
        sub_00101C60();
        sub_00102AC0();
        sub_001051D0();
        sub_00101EE0();
        break;
    case 3:
        sub_000CF330(&g_stats, p, 1.0f);
        r2c_DistTo(o, g_playerObj, 3.1415927f);
        if (s->phase1B8 == 0) {
            if (s->t1B4 > 0.4f) {
                sub_000CF0D0();
                s->phase1B8 = 1;
            }
        } else if (s->phase1B8 == 1) {
            if (s->t1B4 > 3.3f) {
                s->phase1B8 = 2;
                s->t1B4 = 0.0f;
                s->sub1BC = 0;
            }
        } else if (s->phase1B8 == 2) {
            if (s->sub1BC == 0) {
                if (s->t1B4 > 1.083f) {
                    a1b_SetPair(B10_FTOI(27.0f / a50_frameUnits), 1.7f);
                    s->sub1BC = 1;
                    if (aa0_enabled413142)
                        sub_0005EB10(0, 9);
                }
            } else if (s->sub1BC == 1) {
                if (s->t1B4 > 4.316f) {
                    a1b_SetPair(B10_FTOI(53.0f / a50_frameUnits), 4.7f);
                    s->sub1BC = 2;
                    if (aa0_enabled413142)
                        sub_0005EB10(0, 0x11);
                }
            }
            f = s->t1B4 * 0.12987013f;
            if (f > 1.0f)
                f = 1.0f;
            c = (float *)sub_000390A0();
            c[0] = f * 15.0f + 128.0f;
            c[1] = f * 15.0f + 128.0f;
            c[2] = f * 15.0f + 128.0f;
            c[3] = f * 93.0f + 24.0f;
            if (s->t1B4 > 7.7f) {
                acb_SetBoss50(o, 5);
                m1_ListAdd0192B0(m1_snd3E1270, 0);
                acb_Clear3F0A78();
                sub_000CFF90(&g_stats, 0, 0);
            }
        }
        s->t1B4 += b10_frameDelta;
        break;
    }
    r2_ClampToCenter(o);
    r1c_FxCtlSetRate(o, s->i1B0);
}
