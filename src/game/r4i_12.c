/* Area r4i, file 12: second bolt effect update (0x1964F0). Names inferred. */
#include "r4i.h"

int  m1_CamMode0F40B0(void);
float r4c_VecLen(const float *v);   /* 0x000F5F10 */
void *r1c_ListPlayMotion(R4iNodeV *o, void *motion, int a, int b);   /* 0x00035DD0 alias keeps the floor flash apart */
void  sub_00033880b(void *fx, float *m);   /* 0x00033880 alias */

/* 0x1964F0: like r4i_FxBoltUpdate without the part check and hit timer: move the bolt
   while airborne; before a hit, unless the camera is in mode 2 or the probe misses, flash
   (green) at the effect matrix, play sound 0x1CF and destroy it. Otherwise, past 17 from
   its origin: on the floor flash (no loop) and destroy, in the air face along the motion.
   Then below the floor (y <= 0) and within 400 (XZ) of the origin it lives up to 4 s;
   otherwise it is put on the floor, flashes and is destroyed. Stack args (o a). */
void r4i_FxBolt2Update(R4iNodeV *o, R4iActor *a) {
    R4iBolt *w = (R4iBolt *)a->work;
    float col[4];
    float d[4];
    float m[16];
    void *fx;
    if (!(o->flags128 & 0x18)) {
        sub_000F5D40(w->prev60, o->pos60);
        sub_001ADAF0(o->pos60, o->pos60, w->vel44);
    }
    if (w->hit58 == 0 && m1_CamMode0F40B0() != 2 && r4i_BoltProbe(w, 0) != -1) {
        col[0] = 0.0f;
        col[1] = 1.0f;
        col[2] = 0.0f;
        col[3] = 1.0f;
        fx = r4i_ListPlayMotion(o, w->owner->motion130, 1, 1);
        sub_00033880(fx, m);
        sub_00034DD0(fx, &m[12], &m[8], col);
        r4i_Effect494D0(0x1CF, o->pos60, 1);
        r4i_ObjDestroyV(o);
        return;
    }
    r4i_VecSub(d, o->pos60, w->v24);
    if (r4c_VecLen(d) > 17.0f) {
        col[2] = 0.0f;
        col[0] = 0.0f;
        if (o->flags128 & 0x18) {
            col[1] = 1.0f;
            col[3] = 1.0f;
            fx = r1c_ListPlayMotion(o, w->owner->motion130, 0, 1);
            sub_00033880b(fx, m);
            sub_00034DD0(fx, &m[12], &m[8], col);
            r4i_ObjDestroyV(o);
            return;
        }
        col[1] = 0.0f;
        col[3] = 1.0f;
        sub_000F5D40(o->v108, col);
        r4i_VecSub(o->vF8, w->prev60, o->pos60);
    }
    if (!(o->pos60[1] > 0.0f)) {
        if (!(sub_001B2770(o->pos60, w->v24) > 400.0f)) {
            if (a->time6C > 4.0f)
                r4i_ObjDestroyV(o);
            return;
        }
    }
    o->pos60[1] = 0.0f;
    col[0] = 0.0f;
    col[1] = 1.0f;
    col[2] = 0.0f;
    col[3] = 1.0f;
    fx = r4i_ListPlayMotion(o, w->owner->motion130, 0, 1);
    sub_00033880(fx, m);
    sub_00034DD0(fx, &m[12], &m[8], col);
    r4i_ObjDestroyV(o);
}
