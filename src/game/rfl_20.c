/* Area rfl, file 20: enemy steering around obstacles. Names inferred. */
#include "rfl.h"

typedef struct RflTarget20 { uint8_t unk00[0x68]; float f68; } RflTarget20;

void afc_WrapAngle(float *a);                               /* 0x000F5ED0 */
int  m3_ProbeDirF6510(RflActor *o, float a, float d);       /* 0x000F6510 */

/* 0x0F9DB0: turn o towards the player (faster within 30), and when a probe 40 ahead
   at 50 degrees to either side hits, start steering around on the side being turned
   to (st +0xEE = 1 or 2). While steering, keep the heading offset 50 degrees and
   turn by 3 degrees per frame unit; stop when the probe is clear; close to the player
   (under 8) and facing it within 15 degrees, reverse the yaw and switch sides. Then
   step at the boss speed and set st +0xBC when t's +0x68 is over 1.5 and either the
   player is over 80 away or it exceeds st +0xB8. Stack args (o t). */
void rfl_SteerAround0F9DB0(RflActor *o, RflTarget20 *t)
{
    RflAiState *st;
    float dist, d, step, a1, a2;
    st = sub_000F5F80(o);
    dist = r4_DistanceXZ(o->pos60, rfl_playerObj->pos60);
    if (st->sideEE == 0) {
        d = rfl_TurnDelta(o, rfl_playerObj->pos60);
        if (30.0f > dist) step = a50_frameUnits * 0.1134464f;
        else              step = a50_frameUnits * 0.06981317f;
        if (!(d > 0.0f)) step = 0.0f - step;
        o->yaw54 -= step;
        afc_WrapAngle(&o->yaw54);
        a1 = rfl_ActorHeading(o) - 0.87266463f;
        a2 = rfl_ActorHeading(o) + 0.87266463f;
        afc_WrapAngle(&a1);
        afc_WrapAngle(&a2);
        if (m3_ProbeDirF6510(o, a1, 40.0f) || m3_ProbeDirF6510(o, a2, 40.0f)) {
            if (step >= 0.0f) st->sideEE = 1;
            else              st->sideEE = 2;
        }
    } else {
        a1 = rfl_ActorHeading(o);
        if (st->sideEE == 1) {
            step = a50_frameUnits * 0.05235988f;
            a1 = a1 + 0.87266463f;
        } else {
            step = 0.0f - a50_frameUnits * 0.05235988f;
            a1 = a1 - 0.87266463f;
        }
        afc_WrapAngle(&a1);
        o->yaw54 = step + o->yaw54;
        afc_WrapAngle(&o->yaw54);
        if (!m3_ProbeDirF6510(o, a1, 40.0f)) st->sideEE = 0;
        if (8.0f > dist) {
            d = rfl_TurnDelta(o, rfl_playerObj->pos60);
            if (0.2617994f > d && d > -0.2617994f) {
                o->yaw54 = o->yaw54 * -1.0f;
                st->sideEE = (st->sideEE == 1) + 1;
            }
        }
    }
    rfl_ActorStep(o, r2c_BossStepSpeed(o));
    if (t->f68 > 1.5f && (dist > 80.0f || t->f68 > st->waitB8))
        st->doneBC = 1;
}

typedef struct RflShooter20 {
    uint8_t unk00[0x9C];
    int32_t shots9C;           /* +0x9C */
    float   timerA0;           /* +0xA0 */
    uint8_t unkA4[0x98];
    int32_t fx13C;             /* +0x13C */
    uint8_t unk140[0xC0];
    float   spread200;         /* +0x200 */
    int16_t far204;            /* +0x204 */
    int16_t done206;           /* +0x206 */
} RflShooter20;

extern RflShooter20 *rfl_shooter3F6114;  /* 0x003F6114 */
extern float a50_framesPerSecond;        /* 0x0042C964 */
extern const float rfl_muzzle278AE4[4];  /* 0x00278AE4 (2.4, -4.8, -1, 0) */

float sub_000F7C40(RflActor *o, RflActor *t, float rate);
void  sub_001AD940(float *m);
void  sub_001AD8E0(float *d, const float *s, float a);
void  sub_000F5D40(float *d, const float *s);
void  sub_001AD9B0(float *d, const float *m, const float *v);
void  sub_001ADAF0(float *d, const float *a, const float *b);
void  sub_001ADB60(float *d, const float *s, float k);
void  r4c_SpawnShot(RflActor *o, const float *from, const float *to, float speed);   /* 0x00194D90 */
int   sub_000494D0(int id, const float *pos, int a);
void  sub_000F8270(RflShooter20 *s);

/* 0x0FC040: turn o towards the player; keep "far" (+0x204) with hysteresis on the
   distance + 20 against the spread; when the shot timer passes 0.0833 s (first shot)
   or 0.1333 s, aim from the muzzle (offset rotated by the yaw) at a point on a circle
   of radius spread (+ random -2..2) around o in its heading, fire (first shot also
   plays effect 0x16D; spread grows by 7.5 while far) and reset the timer, else count
   it up; leave for state 0x1E when done or when t's +0x68 passes 2. Stack args (o t). */
void rfl_ShootStep0FC040(RflActor *o, RflTarget20 *t)
{
    RflShooter20 *s = rfl_shooter3F6114;
    float m[16], muz[4], from[4], aim[4];
    float d, off, h;
    d = r4_DistanceXZ(o->pos60, rfl_playerObj->pos60);
    sub_000F7C40(o, rfl_playerObj, a50_frameUnits * 0.027052604f);
    d = d + 20.0f;
    if (s->far204) {
        if (s->spread200 >= d) s->far204 = 0;
    } else if (d > s->spread200) {
        s->far204 = 1;
    }
    if (s->shots9C == 0 ? s->timerA0 > 0.0833f : s->timerA0 > 0.1333f) {
        sub_001AD940(m);
        sub_001AD8E0(m, m, o->yaw54);
        sub_000F5D40(muz, rfl_muzzle278AE4);
        sub_001AD9B0(muz, m, muz);
        sub_001ADAF0(from, o->pos60, muz);
        sub_001C7EE1();
        off = (float)(sub_001C7EE1() % 41 - 20) * 0.1f;
        h = rfl_ActorHeading(o);
        aim[0] = sub_001A3EE0(h);
        aim[2] = sub_001A3ED0(h);
        aim[3] = 0.0f;
        aim[1] = 0.0f;
        sub_001ADB60(aim, aim, off + s->spread200);
        sub_001ADAF0(aim, aim, o->pos60);
    }
    if (s->shots9C == 0) {
        if (s->timerA0 > 0.0833f) {
            r4c_SpawnShot(o, from, aim, 110.0f / a50_framesPerSecond);
            s->shots9C++;
            s->timerA0 = 0.0f;
            s->fx13C = sub_000494D0(0x16D, o->pos60, 1);
            goto tail;
        }
    } else if (s->timerA0 > 0.1333f) {
        if (s->far204) s->spread200 = s->spread200 + 7.5f;
        r4c_SpawnShot(o, from, aim, 110.0f / a50_framesPerSecond);
        s->timerA0 = 0.0f;
        goto tail;
    }
    s->timerA0 = s->timerA0 + a50_frameSeconds;
tail:
    if (s->done206) {
        sub_000F8270(s);
        sub_000F3D10(o, (RflActor *)t, 0x1E);
    }
    if (t->f68 > 2.0f) sub_000F3D10(o, (RflActor *)t, 0x1E);
}
