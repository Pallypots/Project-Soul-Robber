/* Area m1, file 377: motion copy between objects. Names inferred. */
#include "m1_motion.h"

int  *sub_00083140(M1MotionCtl *c, int k);
int   m1_StubAD090(void);
void  sub_000831A0(M1MotionCtl *c, int k, int v);
void  sub_00083160(M1MotionCtl *c, void *model);
void  sub_0007FD30(M1MotionRig *rig, int hook, int slot);
void  sub_0007FD60(void *model, int slot);

/* 0x1E8C0: if motion node n has a model-slot link, copy its playback controller into object
   o (keeping o's own rig), restart it when playing, rebind it to o's model and hook the
   slot. Inputs n in ECX, o in EBX; written as ordinary parameters. */
void m1_MotionCopy01E8C0(M1MotionNode *n, M1MotionObj *o) {
    M1MotionLink *l;
    M1MotionCtl *src, *dst;
    M1MotionRig *rig;
    int keep;
    int *p;
    for (l = n->links; l; l = l->next)
        if (l->type == 1)
            break;
    if (!l)
        return;
    dst = o->ctl;
    if (!dst)
        return;
    src = n->ctl;
    if (!src)
        return;
    keep = dst->rigData;
    rig = dst->rig;
    *dst = *src;
    dst->rigData = keep;
    dst->rig = rig;
    rig->blendA = 0;
    dst->rig->blendB = 0;
    o->ctl->owner = o;
    if (!o->ctl->playing)
        return;
    p = sub_00083140(o->ctl, 0);
    m1_StubAD090();
    sub_000831A0(o->ctl, 0, *p);
    m1_StubAD090();
    if (!o->model)
        return;
    sub_00083160(o->ctl, o->model);
    if (l->slot > -1) {
        sub_0007FD30(o->ctl->rig, o->hook, l->slot);
        sub_0007FD60(o->model, l->slot);
    }
}
