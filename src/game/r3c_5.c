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

int r3c_HeadEase181090(R3cWork *w);           /* w=EAX */
void sub_001AD8B0(float *out, const float *in, float a);

/* 0x00181650: three-stage react: stage 0 waits half a second then plays animation 4; stage 1 waits for it
   (then animation 0, timer reset); stage 2 waits half a second and, when the 0x181090 step reports done,
   clears flag 0x40 on the target and runs state 0. Stages 1 and 2 run 0x181090 first. */
void r3c_React181650(R3cObj *obj, R3cObj *act)
{
    R3cWork *w = act->work278;
    void *ok;
    if (w->u0C.s == 1 || w->u0C.s == 2)
        ok = (void *)r3c_HeadEase181090(w);
    else
        ok = act;
    switch ((uint16_t)w->u0C.s) {
    case 0:
        if (w->f10 > 0.5f) {
            sub_000832D0(obj->anim30, 4);
            w->u0C.s++;
            return;
        }
        break;
    case 1:
        if (sub_000F5D00(obj)) {
            sub_000832D0(obj->anim30, 0);
            w->u0C.s++;
            w->f10 = 0.0f;
        }
        return;
    case 2:
        if (w->f10 > 0.5f && ok != 0) {
            w->p34->flags90 &= ~0x40;
            sub_00113040(obj, act, 0);
            return;
        }
        break;
    default:
        return;
    }
    w->f10 += r3c_frameSeconds;
}

/* 0x00181090: ease the head tilt (w->f38) and the yaw toward 0 by a frame step each, re-pose the target bone
   from bone 2 tilted by the angle, and return 1 once both have reached 0.  regargs: w=EAX */
__declspec(noinline) int r3c_HeadEase181090(R3cWork *w)
{
    R3cObj *o = w->obj00;
    R3cBone *b = (R3cBone *)w->p34;
    R3cBone *src;
    float step, m[16];
    int done = 1;
    src = (R3cBone *)sub_0001D0F0(o, 2);
    step = r3c_frameUnits * 0.0031415930f;
    if (w->f38 > step) {
        w->f38 -= step;
        done = 0;
    } else if (0.0f - step > w->f38) {
        w->f38 = step + w->f38;
        done = 0;
    } else {
        w->f38 = 0.0f;
    }
    sub_001AD940(m);
    sub_001AD8B0(m, m, w->f38);
    sub_001AD7C0(b->pose40, src->pose40, b->base00);
    sub_001AD7C0(b->pose40, b->pose40, m);
    step = r3c_frameUnits * 0.0064577186f;
    if (o->f54 > step) {
        o->f54 -= step;
        return 0;
    }
    if (0.0f - step > o->f54) {
        o->f54 += step;
        return 0;
    }
    o->f54 = 0.0f;
    return done;
}

void sub_000CE590(R3cObj *o, int k);
void m1_RandHold172D20(R3cObj *o, R3cObj *act);   /* 0x172D20: o=EAX act=ESI */

/* 0x001732F0: enter the idle state: pick the turn mode (1 for kinds 10-14 and alert kind 1, else 2); alert
   kind 1 plays clip 7, arms its link-8 controller and waits 5 s in state 2; others play clip 0 (7 for alert
   kind 9), alert kinds 0x15/0x16 also wait 5 s, the rest pick a random hold time. */
void r3c_IdleEnter1732F0(R3cObj *obj, R3cObj *act)
{
    uint32_t f;
    int clip;
    obj->flags10 &= ~4u;
    f = act->flags5C & ~1u;
    act->flags5C = f;
    if (obj->i08 == 10 || (obj->i08 >= 11 && obj->i08 <= 14) || (obj->i08 == 1 && (f & 0x1000)))
        act->iB8 = 1;
    else
        act->iB8 = 2;
    if (obj->i08 == 1 && (f & 0x1000)) {
        R3cObj *c;
        sub_00172C90(obj, act, 7);
        c = (R3cObj *)sub_0001D960(obj, 8);
        if (c != 0) {
            c->iCC = 1;
            sub_000CE590(obj, 1);
        }
        goto wait;
    }
    clip = 0;
    if (obj->i08 == 9 && (f & 0x1000))
        clip = 7;
    sub_00172C90(obj, act, clip);
    if ((obj->i08 == 0x15 || obj->i08 == 0x16) && (act->flags5C & 0x1000)) {
wait:
        act->state50 = 2;
        act->f58 = 5.0f;
        return;
    }
    m1_RandHold172D20(obj, act);
}

extern void *r3c_coll42C8E4;
void sub_000EE6D0(void *m, float b);
void sub_0001EB80(void *h);
void sub_0001E9B0(void *coll, R3cObj *o, int a, int b, int c);
int  sub_00173030b(float *pos, R3cObj *o);   /* 0x173030: pos=EAX o=ECX */

/* 0x00173BC0: grow in over two seconds (state 0: scale = (2 - t) * 0.5, then rebuild the model at full size),
   walk to the target spot, and when there enter state 1 (hangs if the timer is still positive); otherwise turn
   toward the spot. */
void r3c_GrowWalk173BC0(R3cObj *obj, R3cObj *act)
{
    if (act->state50 == 0) {
        if (act->f58 >= 0.0f) {
            float s = (2.0f - act->f58) * 0.5f;
            sub_000EE6D0(obj, s);
            obj->fB0 = obj->fE8 * s;
        } else {
            sub_0001EB80(obj);
            sub_0001E9B0(r3c_coll42C8E4, obj, obj->i14C, 5, 0x11);
            sub_000EE6D0(obj, 1.0f);
            obj->fB0 = obj->fE8;
            act->state50++;
        }
    }
    if (sub_00173030b(&act->f74, obj)) {
        obj->flags0C |= 0x20;
        obj->flags10 &= ~0x100u;
        {
            float t = act->f58;
            while (0.0f < t)
                ;
        }
        act->flags4C = 1;
        act->state50 = 0;
        act->f54 = 0.0f;
        r3_fsmEnter32B1B0[1](obj, act);
        return;
    }
    obj->f54 += sub_00113200(obj, &act->f74);
}
