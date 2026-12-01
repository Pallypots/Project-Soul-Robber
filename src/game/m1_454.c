/* Area m1, file 454: stomp clip events (0x00111110). Names inferred. */
#include <stdint.h>
#include "m1_stomp.h"

int    r4d_PartsMask(int parts, int v);
void   rbg_GroupAnim0F3DA0(M1StompObj *o, int a, int b, int c);
float *sub_0001D0F0(M1StompObj *o, int joint);
void   m1_SpawnKindED630(int kind, int id, const float *pos, const float *rot, int z);
void   m1_CamAbsAxis10F130(float *out, M1StompObj *o);
int    aab_Attach36750(M1StompObj *o, int motion);
void   r1c_NodeChainSet4(int h, float x, float y, float z, float w);
void   sub_0010FD50(M1StompObj *o);

/* 0x00111110: per-clip events. Clip 39: when its parts finish, switch to clip 35 and reset
   the timer. Clips 35 and 40: each time the timer passes the next-shock time, spawn a shock
   at joint 21, push the next time to 10 and play motion 5 along the camera axis; when the
   parts finish, reset the timer and go idle. Clip 0: after 1.9 times its speed, run
   0x10FD50. regargs: none (calls 0x10F130 with out=ESI o=EDI and 0x10FD50 with o=EAX). */
void m1_StompEvents111110(M1StompObj *o, M1StompState *h)
{
    float v[4];
    switch (o->anim30->id08) {
    case 39:
        if (r4d_PartsMask(o->anim30->parts14, 0) & 2) {
            rbg_GroupAnim0F3DA0(o, 0x23, 0, 0);
            h->time68 = 0.0f;
        }
        return;
    case 35:
    case 40:
        if (h->time68 >= h->next188) {
            m1_SpawnKindED630(5, 0x15, sub_0001D0F0(o, 0x15) + 0x1c, o->rot50, 0);
            h->next188 = 10.0f;
            m1_CamAbsAxis10F130(v, o);
            r1c_NodeChainSet4(aab_Attach36750(o, 5), v[0], v[1], v[2], v[3]);
        }
        if (r4d_PartsMask(o->anim30->parts14, 0) & 2) {
            h->time68 = 0.0f;
            rbg_GroupAnim0F3DA0(o, 0, 0, 0);
        }
        return;
    case 0:
        if (h->time68 >= h->speedDC * 1.9f)
            sub_0010FD50(o);
        return;
    }
}
