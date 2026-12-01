/* Area r1j, group 23: figure viewer step (0x0004B7A0). Names inferred. */
#include "r1j.h"

typedef struct R1jViewCtx { uint8_t unk000[0x1AC]; float zoom1AC; } R1jViewCtx;

extern uint8_t     m1_stickX42CA5E;              /* 0x0042CA5E */
extern uint8_t     m1_stickY42CA5F;              /* 0x0042CA5F */
extern R1jViewCtx *r1j_viewCtx42C8E4;            /* 0x0042C8E4 */
extern uint32_t   *m1_padMasks2C4AE8;            /* 0x002C4AE8 [0] back, [1] confirm */
int   m1_PadHeld04ECD0(int pad);
int   m1_PadHit04ECE0(int pad);
int   sub_0004ECF0(int pad);
void  rbj_MatRotX(float *d, const float *s, float a);
void  rbj_MatRotY(float *d, const float *s, float a);
void  rbj_MatIdentity(float *m);

/* 0x0004B7A0: figure viewer. Sub-step 0 starts, 1 waits for the fade-in; 2 turns the
   figure with the d-pad (4.5 degrees a frame) and the left stick, zooms with buttons 2/3
   between 30 and 70, resets the view on button 11 and leaves on confirm (sound 2); 3 fades
   out; 4 returns to the menu (mode 2, step 0x11). */
void r1j_FigViewer4B7A0(void)
{
    float *m = r1j_titleObj3E00E8->mat;
    int held = m1_PadHeld04ECD0(0);
    int hit = m1_PadHit04ECE0(0);
    float ax;
    float a;
    R1jViewCtx *c;
    sub_0004ECF0(0);
    switch (r1j_menuFlow.a) {
    case 0:
        r1j_menuFlow.a = 1;
        return;
    case 1:
        if (sub_00072FA0(r1j_fade428F40))
            return;
        r1j_menuFlow.a++;
        return;
    case 2:
        if (held & 0x1000)
            rbj_MatRotX(m, m, 0.0785398185f);
        else if (held & 0x4000)
            rbj_MatRotX(m, m, -0.0785398185f);
        if ((int8_t)(held >> 8) < 0) {
            a = 0.0785398185f;
            goto turnY;
        }
        if (held & 0x2000) {
            a = -0.0785398185f;
        turnY:
            rbj_MatRotY(m, m, a);
        }
        ax = (float)(m1_stickX42CA5E - 0x7f) * -0.03515625f;
        rbj_MatRotX(m, m, (float)(m1_stickY42CA5F - 0x7f) * -0.03515625f * 0.0174532924f);
        rbj_MatRotY(m, m, ax * 0.0174532924f);
        if (held & 4) {
            r1j_viewCtx42C8E4->zoom1AC += 0.25f;
            c = r1j_viewCtx42C8E4;
            if (c->zoom1AC > 70.0f)
                c->zoom1AC = 70.0f;
        } else if (held & 8) {
            r1j_viewCtx42C8E4->zoom1AC -= 0.25f;
            c = r1j_viewCtx42C8E4;
            if (30.0f > c->zoom1AC)
                c->zoom1AC = 30.0f;
        }
        if (m1_padMasks2C4AE8[0] & hit)
            return;
        if (m1_padMasks2C4AE8[1] & hit) {
            r1j_menuFlow.a++;
            sub_00048AF0(2);
            return;
        }
        if (hit & 0x800) {
            rbj_MatIdentity(m);
            rbj_MatRotY(m, m, 3.14159274f);
            r1j_viewCtx42C8E4->zoom1AC = 50.0f;
        }
        return;
    case 3:
        sub_00072F30(r1j_fade428F40, 1, 8.0f, 0, 2);
        r1j_menuFlow.a++;
        return;
    case 4:
        if (sub_00072FA0(r1j_fade428F40))
            return;
        r1j_menuFlow.mode = 2;
        r1j_menuFlow.step = 0x11;
        r1j_menuFlow.a = 0;
        r1j_menuFlow.b = 0;
        return;
    }
}
