/* Area rbl: boss idle step (rbl_11). Names inferred. */
#include "rbl.h"

extern float a50_frameSeconds;          /* 0x0042C85C */
int  aab_Rand(void);                    /* 0x001C7EE1 */
int  rbi_Sound494D0(int id, const float *pos, int loop);

/* 0x00179EC0: boss idle step (fn280): spin the turn rate up, damp the two
   other velocity parts, stop the turn while body flags 0x18 are set, then
   count the work timer down; when it runs out, either hold 15 s (work flag
   8) or play a random growl (0x213/0x214) at the body and reload the timer
   with 6, 7 or 5 s from random bits. A volatile 0x214 keeps the sound pick
   a branch (cl would turn it into arithmetic). Also known as sub_00179EC0. */
void rbl_BossIdle179EC0(RblBody *o, RblBossAct *a)
{
    RblBossWork *w;
    float k;
    int r, r2;

    a->v78[1] += a50_frameUnits * 0.06f;
    a->v78[0] *= 1.0f - a50_frameUnits * 0.1f;
    w = (RblBossWork *)a->work278;
    a->v78[2] *= 1.0f - a50_frameUnits * 0.1f;
    if (o->flags128 & 0x18)
        a->v78[1] = 0.0f;
    o->pos60[3] = 1.0f;
    w->f20 -= a50_frameSeconds;
    if (!(0.0f > w->f20))
        return;
    if (w->flags00 & 8) {
        w->f20 = 15.0f;
        return;
    }
    r = aab_Rand();
    r2 = aab_Rand();
    if (r2 & 1) {
        w->snd28 = rbi_Sound494D0(0x213, o->pos60, 0);
    } else {
        int32_t volatile id = 0x214;
        w->snd28 = rbi_Sound494D0(id, o->pos60, 0);
    }
    if (r & 2)
        k = 6.0f;
    else if (r & 4)
        k = 7.0f;
    else
        k = 5.0f;
    w->f20 = k;
}
