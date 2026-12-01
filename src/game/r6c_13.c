/* Area r6c, file 13: sprite object view refresh. Names inferred. */
#include "r6c.h"

void sub_001AD9B0(R6cVec4 *out, const R6cMtx *m, const R6cVec4 *v);   /* rotate v by m */
void r4j_LookAt(R6cMtx *xf, const R6cVec4 *pos, const R6cVec4 *dir, const R6cVec4 *up);
void sub_00084890(R6cMdlList *l, const R6cMtx *m);
void sub_000848D0(R6cMdlList *l, const R6cVec4 *pos);

/* 0x00079CB0: from the object matrix, turn the z and y axes into a look direction and up
   vector, take the matrix translation as the eye, build the view (0x1AE210) and hand the
   view and the eye to the model list. o arrives in ESI; written here as an ordinary
   parameter. */
void r6c_ObjRefreshView(R6cObj7 *o)
{
    R6cVec4 zAxis, yAxis, eye, dir, up;
    R6cMtx view;
    zAxis.x = 0.0f; zAxis.y = 0.0f; zAxis.z = 1.0f; zAxis.w = 0.0f;
    yAxis.x = 0.0f; yAxis.y = 1.0f; yAxis.z = 0.0f; yAxis.w = 0.0f;
    sub_001AD9B0(&dir, &o->m154, &zAxis);
    dir.w = 1.0f;
    sub_001AD9B0(&up, &o->m154, &yAxis);
    up.w = 1.0f;
    sub_000F5D40(&eye, &o->m154.r[3]);
    eye.w = 1.0f;
    r4j_LookAt(&view, &eye, &dir, &up);
    sub_00084890(o->mdl, &view);
    sub_000848D0(o->mdl, &eye);
}
