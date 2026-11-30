/* Area m1, file 389: fourth enemy type charge-and-release. Names inferred. */
#include "m1_enemy.h"
#include "m1_enemy4.h"

void m1_ChargeShots17E720(M1Enemy4State *s);         /* regargs: s=EAX */
void sub_00033A40(void *fx);

/* 0x17E9B0: charge for 2.8 seconds in the state (then drop the charge effect and release),
   then after 0.34 seconds stop the voice and go to state 3. */
void m1_AiCharge17E9B0(M1Actor *o, M1EnemyAi *e) {
    M1Enemy4State *s = (M1Enemy4State *)e->st;
    volatile int32_t st = s->stage;   /* volatile copy: our cl would fold the two signed tests into one unsigned test */
    if (st < 0 || st > 1)
        return;
    m1_ChargeShots17E720(s);
    if (s->stage == 0) {
        if (e->stateTime > 2.8f) {
            if (s->fx) {
                sub_00033A40(s->fx);
                s->fx = 0;
            }
            s->stage = 1;
            s->timer = 0.0f;
        }
        return;
    }
    if (s->timer > 0.34f) {
        if (s->voice != -1) {
            m1_SndStop048250(s->voice);
            s->voice = -1;
        }
        m1_AiGoto113040(o, e, 3);
        return;
    }
    s->timer += m1_frameRate42C85C;
}

extern float m1_fps42C964;
extern float m1_shotDirs32B788[][4];
void  sub_001ADB60(float *d, const float *a, float k);      /* d = a * k */
void  sub_001ADAF0(float *d, const float *a, const float *b);   /* d = a + b */
void  sub_001AD9F0(float *d, const float *a, const float *b);   /* d = a - b */
void  sub_000F5D40(void *dst, const void *src);            /* copy vec3 */
float sub_000F5F10(const float *v);                        /* length */
void  sub_000C4D30(struct M1Actor *o, int kind, float scale, int a, float size, int b, float size2,
                   float *pos, float *dir, float *up);

/* 0x17E720: fire and move the charge shots: every 0.2 seconds a free slot (of 6) starts a
   shot at the owner; each live shot moves 97 units per second along the aim direction,
   grows (21 per second, up to 25), draws its effect, and dies 90 units from the owner.
   Input s in EAX; written as an ordinary parameter. */
void m1_ChargeShots17E720(M1Enemy4State *s) {
    struct M1Actor *o = s->owner;
    float step[4], p[4], d[4], zero[4];
    float size;
    int i;
    sub_001ADB60(step, m1_shotDirs32B788[s->aim], 97.0f / m1_fps42C964);
    if (s->shotTimer >= 0.2f) {
        for (i = 0; i < 6; i++)
            if (!s->shotOn[i])
                break;
        if (i < 6) {
            s->shotOn[i] = 1;
            s->shotSize[i] = 4.0f;
            sub_000F5D40(s->shotPos[i], o->pos);
        }
        s->shotTimer = 0.0f;
    } else {
        s->shotTimer = s->shotTimer + m1_frameRate42C85C;
    }
    for (i = 0; i < 6; i++) {
        if (!s->shotOn[i])
            continue;
        sub_001ADAF0(s->shotPos[i], s->shotPos[i], step);
        if (25.0f > s->shotSize[i]) {
            s->shotSize[i] = 21.0f / m1_fps42C964 + s->shotSize[i];
            if (s->shotSize[i] > 25.0f)
                s->shotSize[i] = 25.0f;
        }
        zero[0] = 0.0f; zero[1] = 0.0f; zero[2] = 0.0f; zero[3] = 0.0f;
        sub_000F5D40(p, s->shotPos[i]);
        size = s->shotSize[i];
        sub_000C4D30(o, 0xB, 1.0f, 0x43, size, 0, size, p, zero, zero);
        sub_001AD9F0(d, s->shotPos[i], o->pos);
        if (sub_000F5F10(d) > 90.0f) {
            s->shotOn[i] = 0;
            s->shotSize[i] = 0.0f;
        }
    }
}

void sub_00033B30(struct M1Actor *o);
void r3_ClearRec17E4D0(M1Enemy4State *s);                  /* regargs: s=EAX */
void sub_0001EB80(struct M1Actor *o);

/* 0x17E5D0: retire a fourth-type enemy: if its body is live and owns one of the two state
   blocks, stop both voices, detach the body, clear the block, unlink it from the AI and
   mark the body dead. Returns 1 when done. */
int m1_AiRetire17E5D0(struct M1Actor *o, M1EnemyAi *e) {
    M1Enemy4State *s;
    int i;
    if (!(o->drawFlags & 1))
        return 0;
    for (i = 0; i < 2; i++)
        if (m1_e4Pool3FDED8[i].owner == o)
            break;
    if (i >= 2)
        return 0;
    s = &m1_e4Pool3FDED8[i];
    if (s->voice2 != -1) {
        m1_SndStop048250(s->voice2);
        s->voice2 = -1;
    }
    if (s->voice != -1) {
        m1_SndStop048250(s->voice);
        s->voice = -1;
    }
    sub_00033B30(o);
    r3_ClearRec17E4D0(s);
    e->st = 0;
    sub_0001EB80(o);
    o->drawFlags &= ~1u;
    o->bodyFlags |= 0xD;
    return 1;
}
