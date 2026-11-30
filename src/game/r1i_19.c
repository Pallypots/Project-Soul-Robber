/* Area r1i, group 19: per-frame camera update (0x0001A9F0). Names inferred. */
#include "r1i.h"

/* Register-input callees written as ordinary parameters: 0x18E00, 0x1A390 and 0x18E70/0x1A3C0
   take the camera in EAX / ESI. */
void r1_TickFade(R1iCam *c);          /* 0x00018E00 regargs c=EAX */
void r1b_ObjSyncMatrix(R1iCam *c);    /* 0x0001A7A0 */
void sub_00019A60(R1iCam *c);
void r1_LoadCurSet(R1iCam *c);        /* 0x0001A390 regargs c=EAX */
void sub_0001A3C0(R1iCam *c);         /* regargs c=ESI */
void sub_001ADA40(R1iMat d, const R1iMat s);
void sub_00018E70(R1iCam *c);         /* regargs c=ESI */

/* 0x0001A9F0: update camera c (nothing without its settings): keep the previous pair of
   words, then unless the settings freeze it (flag 1) tick its fade, sync its matrix and either
   follow (flag 0x1000: view 4 takes view 2) or frame its target (focusing when one is
   picked, reloading the current set), blend at the settings rate scaled by the frame time
   (framing also limits the aim) and finish; always rebuild +0x10 from view 0 and run 0x18E70. */
void r1i_CamUpdate(R1iCam *c)
{
    if (!c || !c->cfg)
        return;
    c->w244[14] = c->w244[16];
    c->w244[13] = c->w244[15];
    if (!(c->cfg->flags & 1)) {
        r1_TickFade(c);
        r1b_ObjSyncMatrix(c);
        if (c->cfg->flags & 0x1000) {
            r1i_CamFollow(c);
            c->view[4] = c->view[2];
            r1i_CamBlend(c, c->cfg->rate * a50_frameUnits);
        } else {
            r1i_CamFrame(c);
            if (sub_000192C0(c))
                sub_00019A60(c);
            r1_LoadCurSet(c);
            r1i_CamBlend(c, c->cfg->rate * a50_frameUnits);
            r1i_AimLimit((R1iAim *)c);
        }
        sub_0001A3C0(c);
    }
    sub_001ADA40(c->m10, c->view[0].m);
    sub_00018E70(c);
}
