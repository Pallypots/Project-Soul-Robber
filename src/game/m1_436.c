/* Area m1, file 436: stage restart for the three helpers (0x000F8940). Names inferred. */
#include <stdint.h>
#include "m1_trio.h"

extern uint8_t g_stats[];                                  /* 0x0041FEC0 player record */
extern float afc_vec318E18[4];                             /* 0x00318E18 */
extern M1TrioPlayer *g_playerObj;                          /* 0x00420E98 */
extern M1TrioVec m1_trioStart278904[3];                    /* 0x00278904 start spots */
void r2d_PlayerPlace(void *p, const float *pos);
void sub_000CF330(void *p, const float *at, float dist);
M1Trio *sub_000FE3D0(void);
M1Trio *sub_00100110(void);
M1Trio *sub_000FBAF0(void);
void aab_Hide1D700(int part);
void sub_0001D610(void *part);
void m1_PlFlag0FE540(int on);
void sub_000F6AA0(M1Trio *o);
float sub_000F7B80(M1TrioModel *m, const float *at, float limit);
void sub_000832D0(M1TrioAnim *anim, int v);
void sub_000F3D10(M1TrioModel *m, M1Trio *o, int v);
void sub_00033B30(M1TrioModel *m);
void r2_TrioReleaseEffects(void);
void m1_DropHolds185370(void);
void sub_00195110(void);
void sub_0018F690(void);
M1TrioHelper *afc_GetHelper(void);
void sub_00178470(void);

/* 0x000F8940: put the player at (14, 0, -28) facing the stage centre, then reset each of
   the three helpers: start spot, clear held parts and special states, face the player,
   make it visible with its default flags and idle animation. Then release effects and
   holds, rearm the helper marks and run the restart hooks. */
void m1_TrioRestart0F8940(void)
{
    float v[4];
    M1Trio *o;
    M1TrioModel *m;
    M1TrioHelper *h;
    int i;
    volatile int32_t *st;
    M1TrioFlag **pp;
    v[0] = 14.0f;
    v[1] = 0.0f;
    v[2] = -28.0f;
    v[3] = 1.0f;
    r2d_PlayerPlace(g_stats, v);
    sub_000CF330(g_stats, afc_vec318E18, 1.0f);
    for (i = 0; i < 3; i++) {
        if (i == 0)
            o = sub_000FE3D0();
        else if (i == 1)
            o = sub_00100110();
        else if (i == 2)
            o = sub_000FBAF0();
        m = o->model8C;
        o->modeBC = 0;
        m->pos60 = m1_trioStart278904[i];
        st = &o->state6C;
        if (m->kind08 == 3 && *st >= 0x22 && *st <= 0x29) {
            sub_0001D610(m);
            m1_PlFlag0FE540(0);
        }
        if (o->holdF8)
            aab_Hide1D700(o->part98);
        if (o->state6C == 0x1a)
            sub_000F6AA0(o);
        if (g_playerObj)
            sub_000F7B80(m, g_playerObj->pos60, 3.14159274f);
        o->visibleA4 = 1;
        o->model8C->flags10 |= 0x44;
        o->model8C->flags10 &= ~0x220;
        m->flags10 |= 0x141;
        sub_000832D0(o->model8C->anim30, 0);
        sub_000832D0(o->shadow90->anim30, 0);
        sub_000F3D10(o->model8C, o, 2);
        o->modeBC = 0;
        aab_Hide1D700(o->part94);
        sub_00033B30(m);
    }
    r2_TrioReleaseEffects();
    m1_DropHolds185370();
    sub_00195110();
    sub_0018F690();
    h = afc_GetHelper();
    pp = h->marks;
    i = 3;
    do {
        M1TrioFlag *f = *pp;
        if (f && (f->state0C & 1)) {
            f->flags10 |= 8;
            f->state0C &= ~0x20;
        }
        pp++;
    } while (--i);
    sub_00178470();
}
