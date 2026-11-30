/* Area r1i, group 20: camera blend target step (0x0001A710). Names inferred. */
#include "r1i.h"

/* 0x18F60 takes t in EAX and curve A in ESI (curve B on the stack) and returns a float;
   written as ordinary parameters. */
float sub_00018F60(float t, const float *a, const float *b);

/* 0x0001A710: set the camera's blend target: without settings flag 8 it is the curve value at
   t; with it, advance by speed per frame unit and, past 1, wrap back into range (flag 0x10)
   or stop at 1. */
void r1i_CamBlendTarget(R1iCam *c, float t)
{
    R1iAimCfg *g = c->cfg;
    float v;
    if (!(g->flags & 8)) {
        c->blendTo = sub_00018F60(t, g->curveA, g->curveB);
        return;
    }
    v = g->speed * a50_frameUnits + c->blendTo;
    c->blendTo = v;
    if (g->flags & 0x10) {
        if (v > 1.0f) {
            do
                v -= 1.0f;
            while (v > 1.0f);
            c->blendTo = v;
        }
    } else if (v > 1.0f) {
        c->blendTo = 1.0f;
    }
}
