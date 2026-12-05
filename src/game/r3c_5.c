/* Area r3c, file 5: wake-up walk sequence at 0x001730A0. Names inferred. */
#include "r3c.h"

typedef struct R3cClip { uint8_t unk00[0x10]; float len10; } R3cClip;
extern float r3c_wakeSpot32B268[];                 /* 0x0032B268: position, then yaw at [4] */
int sub_00172EE0f(const float *pos, R3cObj *o, float step);   /* 0x172EE0: pos=EAX o=ESI step=stack */
int sub_00173030(const float *pos, R3cObj *o);               /* pos=EAX o=ECX */
int sub_00172F40(float yaw, R3cObj *o, float step);          /* yaw=XMM0 o=EDI step=stack */

/* 0x001730A0: walk to the wake spot, turn, play the stretch animations (state 4 repeats ten times), walk to the
   object's own spot and turn to its yaw (returns 1 when done). Each step plays its clip; the clip rate follows k.
   regargs: obj=EAX act=EBX */
int r3c_Wake1730A0(R3cObj *obj, R3cObj *act, float k)
{
    const float *pos;
    int clip = -1;
    switch (act->state50) {
    case 0:
        pos = r3c_wakeSpot32B268;
        goto walk;
    case 1:
        if (!sub_00173030(r3c_wakeSpot32B268, obj))
            break;
        act->state50++;
        clip = 3;
        goto play;
    case 2:
        if (!sub_00172F40(r3c_wakeSpot32B268[4], obj, r3c_frameUnits * 0.012217305f * k * 2.0f))
            break;
        act->state50++;
        clip = 7;
        goto play;
    case 3:
        if (!sub_000833E0(obj->anim30))
            break;
        act->state50++;
        clip = 6;
        act->i68 = 0;
        goto play;
    case 4:
        if (!sub_000833E0(obj->anim30))
            break;
        if (++act->i68 < 10)
            break;
        act->state50++;
        clip = 8;
        goto play;
    case 5:
        if (!sub_000833E0(obj->anim30))
            break;
        act->state50++;
        clip = 3;
        goto play;
    case 6:
        pos = &act->f74;
    walk:
        if (!sub_00172EE0f(pos, obj, r3c_frameUnits * 0.012217305f * k * 2.0f))
            break;
        act->state50++;
        clip = 1;
        goto play;
    case 7:
        if (sub_00173030(&act->f74, obj)) {
            act->state50++;
            clip = 3;
        }
        if (k > 1.0f)
            k *= 1.5f;
        if (clip < 0)
            break;
        goto play;
    case 8:
        if (sub_00172F40(act->f70, obj, r3c_frameUnits * 0.012217305f * k * 2.0f))
            return 1;
        break;
    }
    goto rate;
play:
    if (act->i60 == 1)
        sub_00172C90(obj, act, clip);
    sub_00172C90(obj, act, clip);
rate:
    sub_001AEDD0(obj->pa30->inst14, ((R3cClip *)sub_00083120(obj->anim30, act->i60))->len10 * k);
    return 0;
}
