/* Area m1, file 461: helper per-frame update by mode (0x000F8EC0). Names inferred. */
#include <stdint.h>
#include "m1_trio.h"

typedef struct M1TrioScene { uint8_t unk000[0x324]; int32_t mode324; } M1TrioScene;

extern float m1_frameRate42C85C;                 /* 0x0042C85C */
M1Trio *sub_000FE3D0(void);
M1Trio *sub_00100110(void);
M1Trio *sub_000FBAF0(void);
int    sub_000F3B50(M1TrioModel *m);
void   aab_Hide1D700(int part);
void   sub_000F62C0(M1Trio *o, int v);
void   m1_ResetInputF6D80(M1TrioModel *m);
void   r1b_RecHideAll(M1TrioModel *m);
void   sub_000F3B70(M1TrioModel *m, int v);
void   rfl_ClampToArena(M1TrioModel *m);
void   sub_000F3CD0(M1TrioModel *m, M1Trio *o);
M1TrioScene *sub_000E0770(void);
void   afc_SetBothAnims(M1Trio *o, int v);
void   r2_TrioReleaseEffects(void);
void   m1_TrioThink0F8860(M1TrioModel *m);
void   m1_TrioFace0F6C50(M1Trio *o);
void   m1_TrioMove0F8D40(M1Trio *o);          /* regargs: o=EAX */
void   m1_TrioAnim0F6330(M1Trio *o);
M1TrioHelper *afc_GetHelper(void);
void   m1_TrioWait0F8C50(void);
void   m1_TrioB1002C0(void);
int16_t m1_DestroyDone194EB0(void);
void   m1_TrioFx0F66E0(M1Trio *o);
void   m1_TrioCheck0F7390(void);

/* 0x000F8EC0: update the helper owning model m (picked by the model's kind) in its current
   mode: 0 hides it and resets its input; 2 runs it fully (think, face, move, animate, the
   kind's own step, effects, hurt flash toggling flag 2); 3 runs a short update; 4 waits for
   the scene to start; 5 runs effects only. Every path ends by keeping m in the arena. */
void m1_TrioUpdate0F8EC0(M1TrioModel *m)
{
    M1Trio *o;
    int k;
    if (!m || m->kind08 == 3)
        o = sub_000FE3D0();
    else if (m->kind08 == 4)
        o = sub_00100110();
    else if (m->kind08 == 5)
        o = sub_000FBAF0();
    else
        o = sub_000FE3D0();
    switch (sub_000F3B50(m)) {
    case 0:
        aab_Hide1D700(o->part94);
        sub_000F62C0(o, 4);
        m1_ResetInputF6D80(m);
        r1b_RecHideAll(m);
        sub_000F3B70(m, 4);
        rfl_ClampToArena(m);
        return;
    case 4:
        sub_000F3CD0(m, o);
        if (sub_000E0770()->mode324) {
            sub_000F3B70(m, 2);
            afc_SetBothAnims(o, 0);
            rfl_ClampToArena(m);
            return;
        }
        break;
    case 2:
        if (sub_000E0770()->mode324 == 2)
            r2_TrioReleaseEffects();
        m1_TrioThink0F8860(m);
        m1_TrioFace0F6C50(o);
        sub_000F3CD0(m, o);
        m1_TrioMove0F8D40(o);
        m1_TrioAnim0F6330(o);
        k = m->kind08;
        if (k == 3) {
            if (o->coolF4 > 0.0f)
                o->coolF4 -= m1_frameRate42C85C;
            if (afc_GetHelper()->busyE8)
                m1_TrioWait0F8C50();
        } else if (k == 4) {
            m1_TrioB1002C0();
        } else if (k == 5) {
            o->done206 = m1_DestroyDone194EB0();
        }
        m1_TrioFx0F66E0(o);
        if (o->flash130 > 0.0f) {
            o->flash130 -= m1_frameRate42C85C;
            m->flags10 |= 4;
            rfl_ClampToArena(m);
            return;
        }
        if (o->visibleA4 == 0) {
            m->flags10 &= ~4;
            rfl_ClampToArena(m);
            return;
        }
        break;
    case 3:
        sub_000F3CD0(m, o);
        m1_TrioAnim0F6330(o);
        m1_TrioFx0F66E0(o);
        if (m->kind08 == 3) {
            m1_TrioCheck0F7390();
            rfl_ClampToArena(m);
            return;
        }
        break;
    case 5:
        m1_TrioFx0F66E0(o);
        break;
    }
    rfl_ClampToArena(m);
}
