/* Area m1, file 549: scripted throw sequence step. Names inferred. */
#include "m1_enemy.h"
#include "m1_script.h"
#include "m1_aim.h"
#include <xmmintrin.h>

extern uint8_t m1_rumbleOn413142;
int   r2d_ScnInWindow(void);                                /* 0x00102F40 */
float rfl_TurnToward(M1Actor *o, const float *pos, float maxStep);   /* 0x000F7B80 */
float rfl_TurnDelta(M1Actor *o, const float *pos);          /* 0x000F7720 */
int   afc_NodeActive(M1Actor *o);                           /* 0x000F5D00 */
float afc_VecLengthXZ(float *v);                            /* 0x000F5F50 */
void  afc_WrapAngle(float *a);                              /* 0x000F5ED0 */
void  aac_Scale3(float *d, const float *s, float k);        /* 0x001ADB60 */
void  b10_ScrSend(int k);                                   /* 0x00101280 */
void  b10_ScrApply1(void);                                  /* 0x00102F10 */
void  m1_CamHeight102950(void);
void  m3_RingStart1029B0(void);
int   acb_PlayerState45(void);                              /* 0x000F6A80 */
void  sub_000F5D40(void *d, const void *s);                 /* 16-byte copy */
int   m1_LockOn0F61D0(M1Actor *o, M1Sphere *s, int mask, float *hit);   /* -1 = no hit */
int   a5b_ShockPlay(int a, int i);                          /* 0x0005EB10 */
void  a1b_SetPair(int frames, float k);                     /* 0x00019350 */
void  b10_ScrApply(int k);                                  /* 0x00101240 */
void  rfl_ActorStep(M1Actor *o, float dist);                /* 0x000F7C70 */
float r2c_DistTo(M1Actor *o, void *target, float step);     /* 0x000F7C40 */
float rfl_ActorHeading(M1Actor *o);                         /* 0x000F76B0 */
float sub_001A3EE0(float a);                                /* sin */
float sub_001A3ED0(float a);                                /* cos */
float m1_Atan2f1A3EC0(float y, float x);
void  r4e_VecSub4(float *d, const float *a, const float *b);
void  r4e_VecNormalize3(float *d, const float *s);
float sub_001B2770(const float *a, const float *b);         /* distance */
extern const float m1_pt3194C8[4];

/* The scripted camera's +0x34 record (only the walk speed read here). */
typedef struct M1CamDrive {
    uint8_t  unk00[0x78];
    float    speed;         /* +0x78 */
} M1CamDrive;
typedef struct M1CamActor {
    uint8_t  unk00[0x34];
    M1CamDrive *drive;      /* +0x34 */
} M1CamActor;

static __forceinline void m1_Add4(float *d, const float *a, const float *b)
{
    d[0] = a[0] + b[0];
    d[1] = a[1] + b[1];
    d[2] = a[2] + b[2];
    ((volatile int32_t *)d)[3] = ((const int32_t *)a)[3];
}

/* 0x103C40: throw phases. Kind 10 keeps the body within 105.5 of the centre (XZ). Phase 0
   turns toward the aim point until within 2.5 degrees; 1 waits for the node and sends 4;
   2 keeps turning, then (kind 11 snaps the yaw) sends 5 and marks the script busy; 3 flies
   the body under gravity, probes a 23 sphere 30 below it, and on touching ground starts the
   ring, rumble and the (85 frames, 6.7) pair and sends 6; 4 waits 0.15 then clears busy;
   5 applies the next script step once the node is active. */
void m1_ThrowStep103C40(M1Actor *o, M1EnemyAi *e)
{
    M1Script *s = m1_scr3F6130;
    float hit[4];
    M1Sphere sp;
    float d;
    if (e->voice == 10) {
        d = afc_VecLengthXZ(o->pos);
        if (d > 105.5f)
            aac_Scale3(o->pos, o->pos, 105.5f / d);
    }
    switch (s->phase) {
    case 0:
        if (!r2d_ScnInWindow())
            return;
        rfl_TurnToward(o, s->aim, m1_frameTime42C858 * 0.0296706f);
        d = rfl_TurnDelta(o, s->aim);
        if (0.0436332338f > d && d > -0.0436332338f)
            s->phase++;
        return;
    case 1:
        if (!afc_NodeActive(o))
            return;
        b10_ScrSend(4);
        s->phase++;
        return;
    case 2:
        rfl_TurnToward(o, s->aim, m1_frameTime42C858 * 0.0296706f);
        if (!afc_NodeActive(o))
            return;
        if (e->voice == 11) {
            o->yaw += rfl_TurnDelta(o, s->aim);
            afc_WrapAngle(&o->yaw);
        }
        b10_ScrSend(5);
        m1_scr3F6130->busy = 1;
        s->phase++;
        return;
    case 3:
        m1_Add4(o->pos, o->pos, s->vel);
        o->posW = 1.0f;
        s->vel[1] -= s->grav;
        m1_CamHeight102950();
        if (!acb_PlayerState45()) {
            sub_000F5D40(sp.c, o->pos);
            sp.c[1] -= 30.0f;
            sp.r = 23.0f;
            m1_LockOn0F61D0(o, &sp, 1, hit);
        }
        if (!(s->vel[1] > 0.0f) || !(o->contact & 0x18))
            return;
        m3_RingStart1029B0();
        if (m1_rumbleOn413142)
            a5b_ShockPlay(0, 0xD);
        a1b_SetPair(_mm_cvtt_ss2si(_mm_set_ss(85.0f / m1_frameTime42C858)), 6.7f);
        s->shake = 4.2f;
        b10_ScrSend(6);
        s->phase++;
        s->timer = 0.0f;
        return;
    case 4:
        if (s->timer > 0.15f) {
            (*(M1Script *volatile *)&m1_scr3F6130)->busy = 0;
            s->phase++;
            return;
        }
        s->timer += m1_frameRate42C85C;
        return;
    case 5:
        if (afc_NodeActive(o))
            b10_ScrApply1();
        return;
    }
}

/* 0x103300: walk-to phases. Phase 0 turns toward the player, walks back at the camera's speed
   and probes a 24.2 sphere at the camera for mask 4: a hit or a caught flag goes to phase 2
   (done), touching a wall to phase 1. Phase 1 turns toward point 0x3194C8 (1 degree per frame
   beyond 77 degrees) and walks while within 90 degrees. Phase 2 walks; past 75 it ends; on a
   wall it picks the side of 0x3194C8 relative to the heading and returns to phase 1. Every
   phase adds the walked distance; a wall with the player above -30 applies 4, done applies 3,
   past 225 or past the script time applies the next step. */
void m1_WalkStep103300(M1Actor *o, M1EnemyAi *e)
{
    M1Script *s = m1_scr3F6130;
    float step = 0.0f - ((M1CamActor *)s->cam)->drive->speed;
    int hitFlag;
    M1Sphere sp;
    float hit[4];
    float w[4];
    float v[4];
    float d;
    switch (s->phase) {
    case 0:
        hitFlag = 0;
        r2c_DistTo(o, g_playerObj, m1_frameTime42C858 * 0.0183259565f);
        rfl_ActorStep(o, step);
        sub_000F5D40(sp.c, ((M1Actor *)s->cam)->pos);
        sp.r = 24.2049980f;
        if (m1_LockOn0F61D0((M1Actor *)s->cam, &sp, 4, hit) != -1)
            hitFlag = 1;
        if (s->caught || hitFlag) {
            s->phase = 2;
            s->done = 1;
        } else if (o->contact & 6) {
            s->phase = 1;
        }
        break;
    case 1:
        d = rfl_TurnDelta(o, m1_pt3194C8);
        if (d > 1.34390354f)
            o->yaw += m1_frameTime42C858 * 0.0174532924f;
        else if (-1.34390354f > d)
            o->yaw = o->yaw - m1_frameTime42C858 * 0.0174532924f;
        afc_WrapAngle(&o->yaw);
        if (1.57079637f > d && d > -1.57079637f)
            rfl_ActorStep(o, step);
        break;
    case 2:
        rfl_ActorStep(o, step);
        if (s->dist > 75.0f) {
            b10_ScrApply1();
            return;
        }
        if (o->contact & 6) {
            d = rfl_ActorHeading(o);
            v[0] = sub_001A3EE0(d);
            v[2] = sub_001A3ED0(d);
            r4e_VecSub4(w, o->pos, m1_pt3194C8);
            w[3] = 0.0f;
            w[1] = 0.0f;
            r4e_VecNormalize3(w, w);
            step = m1_Atan2f1A3EC0(w[0], w[2]);
            d = step - m1_Atan2f1A3EC0(v[0], v[2]);
            afc_WrapAngle(&d);
            if (0.0f > d) {
                s->dir = 0;
                s->phase = 1;
            } else {
                s->dir = 1;
                s->phase = 1;
            }
        }
        break;
    default:
        b10_ScrApply1();
        return;
    }
    step = sub_001B2770(o->pos, s->home) + s->dist;
    s->dist = step;
    if ((o->contact & 6) && !(((M1Actor *)g_playerObj)->pos[1] > -30.0f)) {
        b10_ScrApply(4);
        return;
    }
    if (!s->done) {
        if (step > 225.0f || e->holdTime > s->timer)
            b10_ScrApply1();
        return;
    }
    b10_ScrApply(3);
}
