/* Area m1, file 455: pick an enemy reaction from its condition tables (0x00148F50). Names inferred. */
#include <stdint.h>
#include "m1_probe.h"

extern float m1_frameUnits42C858;                       /* 0x0042C858 */
int  r3_CheckConds147270(int table, M1ProbeTarget *o, M1Probe *h);   /* table=EAX a=EBX b=EDI */
void sub_00147580(M1ProbeTarget *o, int st, M1Probe *h);           /* st=EBX h=ESI */
void sub_00147580b(M1ProbeTarget *o, int st, M1Probe *h);          /* alias keeps two calls apart */

/* 0x00148F50: test condition tables in priority order and start the matching state:
   tables 0-2 give 12, 0x15 gives 0x15, 4 gives 11, 0x13 gives 0x12, 6 gives 8, 7 gives 9,
   5 gives 7, 0xF gives 4, 0xD gives 2, and 0x12 gives 0x13 when locked on a live kind-13
   target (else 4). With none matching, the idle time grows and is kept within 0-200. */
void m1_PickReaction148F50(M1ProbeTarget *o, M1Probe *h)
{
    M1ProbeRig *r;
    float v;
    if (r3_CheckConds147270(0, o, h) || r3_CheckConds147270(1, o, h) || r3_CheckConds147270(2, o, h)) {
        sub_00147580(o, 0xc, h);
        return;
    }
    if (r3_CheckConds147270(0x15, o, h)) {
        sub_00147580(o, 0x15, h);
        return;
    }
    if (r3_CheckConds147270(4, o, h)) {
        sub_00147580(o, 0xb, h);
        return;
    }
    if (r3_CheckConds147270(0x13, o, h)) {
        sub_00147580(o, 0x12, h);
        return;
    }
    if (r3_CheckConds147270(6, o, h)) {
        sub_00147580(o, 8, h);
        return;
    }
    if (r3_CheckConds147270(7, o, h)) {
        sub_00147580(o, 9, h);
        return;
    }
    if (r3_CheckConds147270(5, o, h)) {
        sub_00147580(o, 7, h);
        return;
    }
    if (!r3_CheckConds147270(0xf, o, h)) {
        if (r3_CheckConds147270(0xd, o, h)) {
            sub_00147580(o, 2, h);
            return;
        }
        if (!r3_CheckConds147270(0x12, o, h)) {
            r = h->rig278;
            v = m1_frameUnits42C858 * 0.12f + r->idle68;
            r->idle68 = v;
            if (0.0f > v)
                r->idle68 = 0.0f;
            else if (v > 200.0f)
                r->idle68 = 200.0f;
            return;
        }
        if (h->active0F8 == 1 && (h->target104->flags0C & 1) && h->target104->kind04 == 0xd) {
            sub_00147580(o, 0x13, h);
            return;
        }
    }
    sub_00147580(o, 4, h);
}

/* 0x00149300: second reaction table set: like 0x148F50 but without tables 0xF/0xD, with
   table 0x16 giving state 5, an idle rate of 0.07 and a return to state 4 when the rig's
   mode bit 7 is set after idling. */
void m1_PickReaction149300(M1ProbeTarget *o, M1Probe *h)
{
    M1ProbeRig *r = h->rig278;
    M1ProbeRig *q;
    float v;
    if (r3_CheckConds147270(0, o, h) || r3_CheckConds147270(1, o, h) || r3_CheckConds147270(2, o, h)) {
        sub_00147580(o, 0xc, h);
        return;
    }
    if (r3_CheckConds147270(0x15, o, h)) {
        sub_00147580(o, 0x15, h);
        return;
    }
    if (r3_CheckConds147270(4, o, h)) {
        sub_00147580(o, 0xb, h);
        return;
    }
    if (r3_CheckConds147270(0x13, o, h)) {
        sub_00147580(o, 0x12, h);
        return;
    }
    if (r3_CheckConds147270(6, o, h)) {
        sub_00147580(o, 8, h);
        return;
    }
    if (r3_CheckConds147270(7, o, h)) {
        sub_00147580(o, 9, h);
        return;
    }
    if (r3_CheckConds147270(5, o, h)) {
        sub_00147580(o, 7, h);
        return;
    }
    if (r3_CheckConds147270(0x12, o, h)) {
        if (h->active0F8 == 1 && (h->target104->flags0C & 1) && h->target104->kind04 == 0xd) {
            sub_00147580(o, 0x13, h);
            return;
        }
        sub_00147580b(o, 4, h);
        return;
    }
    if (r3_CheckConds147270(0x16, o, h)) {
        sub_00147580(o, 5, h);
        return;
    }
    q = h->rig278;
    v = m1_frameUnits42C858 * 0.07f + q->idle68;
    q->idle68 = v;
    if (0.0f > v)
        q->idle68 = 0.0f;
    else if (v > 200.0f)
        q->idle68 = 200.0f;
    if (r->mode50 < 0)
        sub_00147580(o, 4, h);
}
