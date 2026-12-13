/* Area m1, file 692: carried-enemy facing step. Names inferred. */
#include "m1_enemy.h"
#include "m1_script.h"

/* Per-file views. */
typedef struct M1Seg692 { uint8_t unk00[0xD8]; float spin; } M1Seg692;          /* +0xD8 */
typedef struct M1Anim692 { uint8_t unk00[8]; int32_t kind; uint8_t unk0C[8]; M1Seg692 *seg; } M1Anim692;
typedef struct M1Grab692 { uint8_t unk00[0x68]; float held; int32_t mode; } M1Grab692; /* +0x68, +0x6C */

extern float  m1_frameTime42C858;
extern float  m1_frameRate42C85C;
float sub_000F7720(void *o, const void *pt);
float sub_000F7C40(void *o, void *tgt, float k);
int   afc_NodeActive(M1Actor *o);
void  sub_00101280(int id);
void  afc_ChangeState(void *cam, M1Script *s, int k);
int   sub_000F6A80(void);

/* 0x00103030: while the scripted camera's anim is kind 1/2 and its segment
   spin lies in [15, 50] frames, turn o toward Jack. Then pick the facing
   message (1 right, 2 left, 0 ahead, by the side value from 0x0F7720) and
   send it: when o's anim is idle only for a clear side, otherwise after
   message -1 once o's node is active. Mode 2 (held past 1.85) or any mode
   but 3 hands o to the camera (state 1); mode 3 first waits for 0x0F6A80
   and then a one-second timer. */
void m1_CarryFace103030(M1Actor *o, M1Grab692 *g)
{
    M1Script *s = m1_scr3F6130;
    M1Anim692 *a;
    float side, t, v;
    int k;

    side = sub_000F7720(o, (uint8_t *)g_playerObj + 0x60);
    a = (M1Anim692 *)((M1Actor *)m1_scr3F6130->cam)->anim;
    if (a->kind == 1 || a->kind == 2) {
        t = 1.0f / m1_frameTime42C858;
        v = a->seg->spin;
        if (v >= t * 15.0f && t * 50.0f >= v)
            sub_000F7C40(o, g_playerObj, m1_frameTime42C858 * 0.02617994f);
    }
    if (((M1Anim692 *)o->anim)->kind == 0) {
        if (side > 0.6632251f)
            k = 1;
        else if (-0.6632251f > side)
            k = 2;
        else
            goto sent;
    } else {
        if (!afc_NodeActive(o))
            goto sent;
        sub_00101280(-1);
        if (side > 0.6632251f)
            k = 1;
        else if (-0.6632251f > side)
            k = 2;
        else
            k = 0;
    }
    sub_00101280(k);
sent:
    if (g->mode == 2) {
        if (!(g->held > 1.85f))
            return;
    } else if (g->mode == 3) {
        goto mode3;
    }
take:
    if (afc_NodeActive(o) || ((M1Anim692 *)o->anim)->kind == 0) {
        void *volatile cam = m1_scr3F6130->cam;
        while (cam == 0)
            ;
        afc_ChangeState(cam, m1_scr3F6130, 1);
        m1_scr3F6130->camTaken = 1;
    }
    return;
mode3:
    if (s->phase == 0) {
        if (sub_000F6A80())
            return;
        s->phase = 1;
        s->timer = 0.0f;
        return;
    }
    if (s->timer > 1.0f)
        goto take;
    s->timer += m1_frameRate42C85C;
}
