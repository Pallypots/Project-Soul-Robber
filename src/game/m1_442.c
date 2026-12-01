/* Area m1, file 442: put the three helpers into a restart mode (0x000F71D0). Names inferred. */
#include <stdint.h>
#include "m1_trio.h"

extern uint8_t g_stats[];                                  /* 0x0041FEC0 player record */
extern float m1_frameUnits42C858;                          /* 0x0042C858 */
M1Trio *sub_000FE3D0(void);
M1Trio *sub_00100110(void);
M1Trio *sub_000FBAF0(void);
void aab_Hide1D700(int part);
void sub_0001D610(void *part);
void m1_PlFlag0FE540(int on);
void sub_000F6AA0(M1Trio *o);
void sub_000832D0(M1TrioAnim *anim, int v);
void sub_000F3B70(M1TrioModel *m, int v);
void sub_000F3D10(M1TrioModel *m, M1Trio *o, int v);
void r2_TrioReleaseEffects(void);
void m1_DropHolds185370(void);
void sub_00195110(void);
void sub_0018F690(void);
void sub_000CFF90(void *p, int a, float t);
void sub_000E63A0(int v);
M1TrioHelper *afc_GetHelper(void);

/* 0x000F71D0: give each helper restart mode `mode`: visible with default flags, pose 3,
   shown, held part hidden. Mode 1 also ends a special state, sets a 35-frame wait (none for
   a kind-3 model in states 0x23-0x25) and plays clip 0x14; mode 0 switches both models to
   clip 0x1C and plays 0x10. Then release effects and holds, arm the first helper, turn the
   player and rearm the helper marks. regargs: mode=EAX. */
void m1_TrioMode0F71D0(int mode)
{
    int i;
    M1Trio *o = 0;
    M1TrioModel *m;
    uint32_t *f;
    volatile int32_t *st;
    M1TrioHelper *h;
    M1TrioFlag **pp;
    int arg;
    for (i = 0; i < 3; i++) {
        if (i == 0)
            o = sub_000FE3D0();
        else if (i == 1)
            o = sub_00100110();
        else if (i == 2)
            o = sub_000FBAF0();
        m = o->model8C;
        o->visibleA4 = 1;
        f = &m->flags10;
        *f |= 0x44;
        o->model8C->flags10 &= ~0x220;
        sub_000F3B70(m, 3);
        *f = (*f & ~0x200) | 0xd;
        o->modeE4 = mode;
        sub_0001D610(m);
        aab_Hide1D700(o->part94);
        if (mode == 1) {
            if (o->state6C == 0x1a)
                sub_000F6AA0(o);
            o->wait12C = 0x23;
            st = &o->state6C;
            if (m->kind08 == 3 && *st >= 0x23 && *st <= 0x25)
                o->wait12C = 0;
            arg = 0x14;
        } else if (mode == 0) {
            if (m->anim30->id08 != 0x1c) {
                sub_000832D0(o->model8C->anim30, 0x1c);
                sub_000832D0(o->shadow90->anim30, 0x1c);
            }
            arg = 0x10;
        } else {
            continue;
        }
        sub_000F3D10(o->model8C, o, arg);
        o->modeBC = 0;
    }
    m1_PlFlag0FE540(0);
    r2_TrioReleaseEffects();
    m1_DropHolds185370();
    sub_00195110();
    sub_0018F690();
    sub_000FE3D0()->readyE8 = 1;
    sub_000CFF90(g_stats, 1, 36000.0f / m1_frameUnits42C858);
    sub_000E63A0(6);
    h = afc_GetHelper();
    pp = h->marks;
    i = 3;
    do {
        M1TrioFlag *g = *pp;
        if (g && (g->state0C & 1))
            g->flags10 |= 8;
        pp++;
    } while (--i);
}
