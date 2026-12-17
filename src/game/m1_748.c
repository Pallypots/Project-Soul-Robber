/* Area m1, file 748: first enemy type, hit handler. Names inferred.
   Types come from m1_enemy.h / m1_enemy1.h. */
#include <stdint.h>
#include "m1_enemy.h"
#include "m1_enemy1.h"

typedef struct M1Slot748 { uint8_t unk00[0x0C]; int32_t live; } M1Slot748;

void  sub_00139EF0(M1Actor *o, M1EnemyAi *e, const float *v, int k);   /* aim the rig at v */
int   sub_00139E10(M1Actor *o, const float *v);                         /* facing test */
void  sub_001131E0(M1EnemyAi *e, float dmg);
M1Slot748 *sub_001133E0(M1EnemyAi *e, int k);
void  sub_000C75E0(M1Actor *o);
void  sub_000F5D40(float *d, const float *s);

/* Stun time for a blow of strength n: n frames of 144 at 60 per second. */
#include <xmmintrin.h>
#define M1_MUL2_748(x) _mm_cvtss_f32(_mm_mul_ss(_mm_set_ss(x), _mm_set_ss(2.0f)))
#define M1_MULK(x,k) _mm_cvtss_f32(_mm_mul_ss(_mm_set_ss(x), _mm_set_ss(k)))
#define M1_STUN748(n) ((float)((n) * 0x90) / m1_frameTime42C858 * m1_frameRate42C85C)

/* 0x13AD50: take a hit (first enemy type). The blow kind picks the reaction state (k), the
   damage actually applied (d) and the result (r: 1 hit taken, 0 blocked, -1 no reaction);
   unknown kinds return 0. Afterwards stop the voice, loop sound and effect, apply the
   damage, die (state 8) when the health is gone, else enter the reaction state unless it
   is the current one (kept, aim and dash states always re-enter). */
int m1_E1TakeHit13AD50(M1Actor *o, M1EnemyAi *e, M1Hit *hit) {
    M1Enemy1State *s = (M1Enemy1State *)e->st;
    M1Enemy1State *t;
    M1Slot748 *q;
    int k = -1, r = 1, n, st;
    volatile int keep = 0;            /* volatile: cl would derive the 1 from k */
    const float *dv;
    volatile int ds = 1;              /* 0 on the paths that skip the flag store */
    float d = hit->damage, zone, h;
    uint32_t f;

    switch (hit->kind) {
    case 1: case 2: case 3:
        if (e->state == 4) {
            k = 0x17;
            sub_00139EF0(o, e, 0, 1);
            f = s->aiFlags | 0x10000000;
            break;
        }
        switch (hit->kind) {
        case 1:
            k = 0x15;
            if (sub_00139E10(o, hit->dir))
                f = s->aiFlags | 0x80000000;
            else
                f = s->aiFlags & 0x7FFFFFFF;
            keep = 1;
            break;
        case 2:
            k = 0x16;
            { ds = 0; break; }
        case 3:
            k = 0x17;
            sub_00139EF0(o, e, hit->dir, 1);
            { ds = 0; break; }
        }
        { ds = 0; break; }
    case 5:
        if (hit->arg) {
            s->aiFlags |= 0x10000000;
            k = 0x17;
        } else {
            k = 0x15;
            keep = 1;
            e->move[1] = 0.0f;
        }
        sub_00139EF0(o, e, 0, hit->arg);
        { ds = 0; break; }
    case 15:
        s->aiFlags |= 0x1000000;
        /* fall through */
    case 14:
        k = 0x20;
        d = 0.0f;
        r = -1;
        { ds = 0; break; }
    case 26: case 28:
        if (e->state == 0x23)
            return 0;
        k = 0x21;
        d = 0.0f;
        r = -1;
        { ds = 0; break; }
    case 16: case 17:
        k = 0x22;
        d = 0.0f;
        r = -1;
        { ds = 0; break; }
    case 8: case 13:
        k = 0x23;
        { ds = 0; break; }
    case 6:
        dv = 0;
        goto facing;
    case 18: case 19: case 20: case 21:
        k = 0x24;
        d = 0.0f;
        r = -1;
        { ds = 0; break; }
    case 12:
        k = -1;
        r = -1;
        if (e->state != 0x25)
            { ds = 0; break; }
        f = s->aiFlags;
        if (f & 0x200000) {
            f &= ~0x200000u;
            r = 1;
        } else {
            d = 0.0f;
            f |= 0x200000;
            r = 0;
        }
        break;
    case 7: case 9:
        if (sub_001C7EE1() % 0x70 < 1) {
            volatile int kk = 0x1B;    /* cl would derive 0x1B from the divisor */
            k = kk;
            r = 0;
            d = 0.0f;
            { ds = 0; break; }
        }
        t = (M1Enemy1State *)e->st;
        k = 0x15;
        if (sub_00139E10(o, hit->dir)) {
            t->aiFlags |= 0x80000000;
            keep = 1;
        } else {
            t->aiFlags &= 0x7FFFFFFF;
            keep = 1;
        }
        { ds = 0; break; }
    case 42:
        k = 0x25;
        sub_000F5D40(e->shove, hit->dir);
        e->shoveScale = 1.0f;
        d = 0.0f;
        r = -1;
        { ds = 0; break; }
    case 43:
        {
            volatile int32_t vs = e->state;   /* two signed tests, not one range check */
            if (!(vs < 0x15 || vs > 0x26 || vs == 0x1F))
                return 0;
        }
        if (!(e->aiFlagByte[0] & 1)) {
            k = 0x1F;
            q = sub_001133E0(e, 6);
            if (q)
                q->live = 0;
        }
        r = -1;
        { ds = 0; break; }
    case 34:
        h = hit->pos[1] - o->pos[1];
        zone = (o->rig->bones[s->bone].height + s->boneOfs - o->pos[1]) * 0.333333343f;
        f = s->aiFlags & 0xF1FFFFFF;
        k = 0x18;
        if (ds)
        s->aiFlags = f;
        if (h > zone)
            f |= 0x2000000;
        else if (h >= M1_MUL2_748(zone) && zone >= h)
            f |= 0x4000000;
        else
            f |= 0x8000000;
        break;
    case 35:
        k = 0x17;
        sub_00139EF0(o, e, 0, 1);
        f = s->aiFlags | 0x10000000;
        break;
    case 31:
        n = hit->level + 1;
        k = 0x19;
        if (sub_001C7EE1() % 2 < 1)
            n++;
        e->timer = M1_STUN748(n);
        s->aiFlags = (s->aiFlags & ~0x20000000u) | 0x40000000;
        d = 0.0f;
        r = -1;
        { ds = 0; break; }
    case 30:
        f = s->aiFlags & 0x9FFFFFFF;
        k = 0x19;
        d = 0.0f;
        r = -1;
        break;
    case 32:
        n = hit->level + 1;
        k = 0x26;
        if (sub_001C7EE1() % 2 < 1)
            n++;
        e->timer = M1_STUN748(n);
        { ds = 0; break; }
    case 36:
        f = (s->aiFlags & 0xBFFFFFFF) | 0x20000000;
        k = 0x19;
        d = 0.0f;
        r = -1;
        break;
    case 10:
        dv = hit->dir;
    facing:
        k = 0x15;
        if (sub_00139E10(o, dv))
            f = s->aiFlags | 0x80000000;
        else
            f = s->aiFlags & 0x7FFFFFFF;
        break;
    case 11:
        k = 0x17;
        sub_00139EF0(o, e, hit->dir, 1);
        f = s->aiFlags | 0x10000000;
        break;
    default:
        return 0;
    }
    if (ds)
        s->aiFlags = f;
done:
    if (e->voice >= 0) {
        m1_SndStop048250(e->voice);
        e->voice = -1;
    }
    m1_ObjSnd05BE30(o->loopSnd);
    if (e->fx) {
        sub_00033A70(e->fx);
        e->fx = 0;
    }
    if (e->state == 0x26 && k != 0x26)
        sub_00113AA0(o, e);
    sub_001131E0(e, d);
    if (0.0f >= e->hp) {
        m1_AiGoto113040(o, e, 8);
        m1_AiReset1134B0(e);
        if (hit->kind == 0x20)
            sub_000C75E0(o);
        return r;
    }
    if (k >= 0 && (keep || e->state != k || k == 0x20 || k == 0x22 || k == 0x17)) {
        e->ctlFlags &= 0xFFFFFE8F;
        s->aiFlags &= 0xFFBFFFFD;
        s->combo = 0;
        m1_AiReset1134B0(e);
        m1_AiGoto113040(o, e, k);
    }
    return r;
}

typedef struct M1Tg748 { uint8_t unk00[0xFC]; float face; } M1Tg748;
int   m1_FrontHit11A120(M1EnemyAi *e, M1Actor *o, M1Hit *hit); /* regargs e=EAX o=EDI */
int   r2_RecHit(void *p, int arg);                               /* regargs p=ESI */
void  r2_BodyReattach(M1EnemyAi *e, M1Actor *o);                 /* regargs e=EAX o=EDI */
void  r2_BodyAdjust14(M1EnemyAi *e);                             /* regargs e=EAX */
void  b4c_Timer1437E0(M1Actor *o, M1EnemyAi *e, int arm);
void *sub_000EDBE0(int a, int kind);
M1Tg748 *sub_0001D960(void *o, int k);
float sub_001A3F30(float x);                                     /* fabs */
void  sub_0019E970(float a, float b);                           /* screen shake */

/* 0x11B2F0: take a hit (first enemy type, variants 3 and 4). A blow from the front is
   handled by 0x11A120 (1: state 0x10; 2: blocked, shake and spark). Variant 3 heals
   from kinds 0x22/0x23, variant 4 takes 1.5x reversed from 0x20; then a partner of the
   other variant may react. Kinds pick the state (k, 0x270F = none) and whether damage
   builds toward a stagger (st). Afterwards apply the damage, set rage below 30% health,
   stagger past half health of piled-up damage, die (state 2), or enter the state. */
int m1_E1TakeHit11B2F0(M1Actor *o, M1EnemyAi *e, M1Hit *hit) {
    M1Enemy1State *s = (M1Enemy1State *)e->st;
    int k, r, st, fr, n;
    void *tg;
    const float *dv;
    float d, zone, h;
    uint32_t f;

    fr = m1_FrontHit11A120(e, o, hit);
    if (fr == 1) {
        volatile int kv = 0x10;     /* volatile: cl would form 0x10 as fr + 0xF */
        k = kv;
        r = 0;
        goto stop;
    }
    if (fr == 2) {
        r = 0;
        k = 0x14;
        n = hit->kind;
        if (n > 0 && (n <= 3 || n == 5))
            sub_0019E970(3.0f, 2.0f);
        sub_000494D0(0xC9, o->pos, 0);
        sub_00036750(o, 0xC);
        if (s->aiFlags & 1)
            return 0;
        goto stop;
    }
    s->aiFlags &= ~3u;
    if ((e->aiFlagByte[0] & 1) && hit->kind != 0x1E)
        return 0;
    d = hit->damage;
    switch (o->subKind) {
    case 3:
        if (hit->kind == 0x22 || hit->kind == 0x23)
            d = M1_MULK(d, -1.0f);
        break;
    case 4:
        if (hit->kind == 0x20)
            d = M1_MULK(d, -1.5f);
        break;
    }
    hit->damage = d;
    switch (o->subKind) {
    case 3: n = 4; goto partner;
    case 4: n = 3;
    partner:
        tg = sub_000EDBE0(2, n);
        if (tg && sub_001A3F30(sub_0001D960(tg, 4)->face) <= 0.349065870f)
        {
            volatile int sel = ((int)(sub_001C7EE1() % 2 >= 1) - 1) & ~2;   /* volatile stops cmov */
            r2_RecHit(tg, sel + 0xD);                                         /* 0xD or 0xA */
        }
        break;
    }
    r = 1;
    st = 0;
    switch (hit->kind) {
    case 1: case 2: case 3: case 6: case 7: case 9:
        k = 0x270F;
        st = 1;
        break;
    case 5:
        if (!hit->arg) {
            k = 0x270F;
            st = 1;
            break;
        }
        /* fall through */
    case 8:
        dv = 0;
        goto aim;
    case 34:
        switch (o->subKind) {
        case 3:
            goto weak;
        case 4:
            if (e->state == 0xC)
                return 0;
            if (sub_001C7EE1() % 8 < 1)
                goto fall;
            h = hit->pos[1] - o->pos[1];
            zone = (o->rig->bones[s->bone].height + s->boneOfs - o->pos[1]) * 0.333333343f;
            f = s->aiFlags & 0xF1FFFFFF;
            k = 0x18;
            s->aiFlags = f;
            if (h > zone)
                s->aiFlags = f | 0x2000000;
            else if (h >= M1_MUL2_748(zone) && zone >= h)
                s->aiFlags = f | 0x4000000;
            else
                s->aiFlags = f | 0x8000000;
            break;
        default:
            k = r;
            break;
        }
        break;
    case 35:
        switch (o->subKind) {
        case 3:
            k = 0x16;
            r = -1;
            break;
        case 4:
            k = 0x12;
            sub_00139EF0(o, e, 0, 1);
            break;
        default:
            k = r;
            break;
        }
        st = 1;
        break;
    case 30: case 31:
        f = s->aiFlags & 0xDFFFFFFF;
        goto still;
    case 32:
        switch (o->subKind) {
        case 3:
            k = 0x17;
            if (e->state == k)
                break;
            if (sub_001C7EE1() % 8 < 1) {
            fall:
                m1_AiGoto113040(o, e, 0xC);
                return 0;
            }
            e->timer = (float)((hit->level + 1) * 0x5A) / m1_frameTime42C858 * m1_frameRate42C85C;
            break;
        case 4:
        weak:
            k = 0x16;
            r = -1;
            break;
        default:
            k = r;
            break;
        }
        break;
    case 36:
        f = s->aiFlags | 0x20000000;
    still:
        k = 0x13;
        s->aiFlags = f;
        d = 0.0f;
        r = -1;
        break;
    case 10:
        k = 0x270F;
        st = 1;
        break;
    case 11:
        dv = hit->dir;
    aim:
        k = 0x11;
        sub_00139EF0(o, e, dv, 0);
        st = 1;
        break;
    case 14: case 15: case 26: case 28:
        return 0;
    default:
        k = 0x270F;
        break;
    }
    sub_001131E0(e, d);
    if (e->hp > e->hpMax)
        e->hp = e->hpMax;
    f = s->aiFlags;
    if (!(f & 0x80) && e->hpMax * 0.3f > e->hp && 0.0f >= s->rageWait) {
        s->aiFlags = f | 0x80;
        s->rageWait = 12.0f;
    }
    s->hitSum += d;
    if (st == 1 && s->hitSum > e->hpMax * 0.5f) {
        k = 0x12;
        sub_00139EF0(o, e, hit->dir, 1);
        s->hitSum = 0.0f;
        goto stop;
    }
    if (k == 0x270F)
        goto kept;
stop:
    if (e->voice >= 0) {
        m1_SndStop048250(e->voice);
        e->voice = -1;
    }
    m1_ObjSnd05BE30(o->loopSnd);
    if (e->fx) {
        sub_00033A70(e->fx);
        e->fx = 0;
    }
kept:
    if (e->state == 0x17 && k != 0x17)
        r2_BodyReattach(e, o);
    if (0.0f >= e->hp) {
        m1_AiGoto113040(o, e, 2);
        m1_AiReset1134B0(e);
        if (hit->kind == 0x20)
            sub_000C75E0(o);
        return r;
    }
    if (k == 0x270F) {
        if (e->state == 0x17) {
            k = 0x11;
            sub_00139EF0(o, e, hit->dir, 0);
            {
                volatile int rv = 1;    /* volatile: cl would form 1 as k - 0x10 */
                r = rv;
            }
        } else {
            r2_BodyAdjust14(e);
            b4c_Timer1437E0(o, e, 1);
            return r;
        }
    } else
        b4c_Timer1437E0(o, e, 0);
    if (e->state != k || k == 0x11 || k == 0x14 || k == 0x18 || k == 0x16) {
        e->ctlFlags &= 0xFFFFFE8F;
        m1_AiReset1134B0(e);
        m1_AiGoto113040(o, e, k);
    }
    return r;
}
