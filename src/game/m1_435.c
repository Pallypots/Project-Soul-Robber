/* Area m1, file 435: stage controller mode switch (0x00107560). Names inferred. */
#include <stdint.h>
#include <xmmintrin.h>
#include "m1_stagectl.h"

extern uint8_t g_stats[];                                   /* 0x0041FEC0 player record */
M1StageComp *sub_0001D960(M1StageCtl *o, int kind);
void sub_000F3B30(M1StageCtl *o, int v);
void sub_000F3B00(M1StageCtl *o, int v);
void r2d_PlayerPlace(void *p, const float *pos);
void sub_000CF330(void *p, const float *at, float dist);
void sub_0001D610(void *part);
void r2c_ReleaseKids(M1StageCtl *o);
void r4c_FreeDynRecs(void);
void sub_001895A0(void);

/* 0x00107560: hang on a null controller; event 3 unlocks the camera. Mode 1 runs 0xF3B30;
   modes 0 and 4 run 0xF3B00; modes 2 and 3 also put the player at (0, 0, 21.65) facing
   (0, 0, 80); mode 2 then resets the controller's scale, velocity and turn, shows both
   parts, releases its children and frees the dynamic records. */
void m1_StageMode107560(M1StageCtl *o, int mode, int ev)
{
    float v[4];
    M1StageComp *c;
    if (!o)
        for (;;)
            ;
    c = sub_0001D960(o, 5);
    if (ev == 3)
        c->cam64->lock998 = 0;
    switch (mode) {
    case 1:
        sub_000F3B30(o, 1);
        return;
    case 2:
        sub_000F3B00(o, 1);
        v[0] = 0.0f;
        v[1] = 0.0f;
        v[2] = 21.65f;
        v[3] = 1.0f;
        r2d_PlayerPlace(g_stats, v);
        v[0] = 0.0f;
        v[1] = 0.0f;
        v[2] = 80.0f;
        v[3] = 1.0f;
        sub_000CF330(g_stats, v, 8.0f);
        o->scale70[2] = 1.2f;
        o->scale70[1] = 1.2f;
        o->scale70[0] = 1.2f;
        o->vel50[0] = 0.0f;
        o->vel50[1] = 0.0f;
        o->vel50[2] = 0.0f;
        o->alpha7C = 1.0f;
        c->turnA4 = 0.0f;
        c->turnA0 = 0.0f;
        sub_0001D610(o);
        sub_0001D610(o->part150);
        r2c_ReleaseKids(o);
        r4c_FreeDynRecs();
        sub_001895A0();
        return;
    case 3:
        sub_000F3B00(o, 1);
        v[0] = 0.0f;
        v[1] = 0.0f;
        v[2] = 21.65f;
        v[3] = 1.0f;
        r2d_PlayerPlace(g_stats, v);
        v[0] = 0.0f;
        v[1] = 0.0f;
        v[2] = 80.0f;
        v[3] = 1.0f;
        sub_000CF330(g_stats, v, 8.0f);
        return;
    case 0:
    case 4:
        sub_000F3B00(o, 1);
        return;
    }
}
