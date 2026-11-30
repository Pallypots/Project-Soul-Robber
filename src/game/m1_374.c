/* Area m1, file 374: entity overlap test. Names inferred. Types come from m1_ent.h. */
#include <xmmintrin.h>
#include "m1_ent.h"

/* 0x98230: does entity self's reach sphere touch another solid entity? The first one it
   touches is marked (flag 0x2000) and 1 is returned. A kind-0xBB entity without entity flag
   2 only counts kind-0x73 targets. Input self in EDI; written as an ordinary parameter. */
int m1_EntTouchAny098230(M1Ent *self) {
    M1Actor *a = self->actor;
    M1Volume me, other;
    float hit[4];
    M1Ent *t;
    int i;
    sub_000F5D40(me.pos, a->pos);
    me.radius = a->colReach;
    for (i = 0; i < 32; i++) {
        t = &m1_ents4242C0[i];
        if (t && (t->flags & 0x80000001) && self != t && (int8_t)t->flags < 0) {
            sub_0009F710(t->actor, &other);
            other.height = _mm_cvtss_f32(_mm_mul_ss(_mm_set_ss(other.height), _mm_set_ss(-1.0f)));
            if ((other.radius != 0.0f || other.height != 0.0f) && sub_000EE2B0(&me, &other, hit)) {
                if (self->kind == 0xBB && !(self->entFlags & 2) && t->kind != 0x73)
                    return 0;
                t->flags |= 0x2000;
                return 1;
            }
        }
    }
    return 0;
}

/* 0x18BBB0: does a 4-unit sphere around actor self touch any kind-2 or kind-4 object
   (other than itself)? Input self in ESI; written as an ordinary parameter. */
int m1_ActorTouchAny18BBB0(M1Actor *self) {
    int kinds[3];
    M1Volume me, other;
    float hit[4];
    M1Actor *o;
    int i;
    kinds[0] = 2;
    kinds[1] = 4;
    kinds[2] = 0;
    sub_000F5D40(me.pos, self->pos);
    me.radius = 4.0f;
    for (i = 0; i < 2; i++) {
        for (o = sub_000EDC20(kinds[i], -1); o; o = sub_000EDC20(-1, -1)) {
            if (self->id == o->id && self->kind == o->kind && self->subKind == o->subKind)
                continue;
            sub_000EDEC0(o, &other);
            other.height = _mm_cvtss_f32(_mm_mul_ss(_mm_set_ss(other.height), _mm_set_ss(-1.0f)));
            if ((other.radius != 0.0f || other.height != 0.0f) && sub_000EE2B0(&me, &other, hit))
                return 1;
        }
    }
    return 0;
}

#include "m1_player.h"
#include "m1_fx.h"
extern M1FxSlot m1_entsE41E2A0[32];
void *sub_00171AA0(M1Player *pl, int kind);                  /* effect parameters for kind */
int   m1_FxStart0C4C90(int kind, int a, float scale, void *params, float *pos, float *dir, float *up);

/* 0x0BD670: start effect kind at the object the player is holding: centred a quarter of its
   height up, scaled to 1.2x its radius; the effect follows the object. Inputs player in EBX,
   kind in EDI; written as ordinary parameters. */
void m1_FxOnHeld0BD670(M1Player *pl, int kind) {
    float pos[4], dir[4];
    M1Volume vol;
    float scale;
    void *params;
    int i;
    if (!pl->held)
        return;
    pos[0] = 0.0f; pos[1] = 0.0f; pos[2] = 0.0f; pos[3] = 1.0f;
    dir[0] = 0.0f; dir[1] = 0.0f; dir[2] = 0.0f; dir[3] = 1.0f;
    params = 0;
    sub_000EDEC0(pl->held, &vol);
    sub_000F5D40(pos, vol.pos);
    pos[1] = vol.height * 0.25f + pos[1];
    pos[3] = 1.0f;
    scale = vol.radius * 1.2f;
    if (kind < 14)
        params = sub_00171AA0(pl, kind);
    i = m1_FxStart0C4C90(kind, 0, scale, params, pos, dir, dir);
    if (i >= 0) {
        m1_entsE41E2A0[i].flags |= 2;
        m1_entsE41E2A0[i].owner = pl->held;
    }
}

/* 0x98130: does entity self's reach sphere touch any kind-2, -4 or -5 object other than its
   own? Input self in EAX; written as an ordinary parameter. */
int m1_EntTouchKinds098130(M1Ent *self) {
    int kinds[3];
    M1Volume me, other;
    float hit[4];
    M1Actor *a = self->actor;
    M1Actor *o;
    int i;
    kinds[0] = 2;
    kinds[1] = 4;
    kinds[2] = 5;
    sub_000F5D40(me.pos, a->pos);
    me.radius = a->colReach;
    for (i = 0; i < 3; i++) {
        for (o = sub_000EDC20(kinds[i], -1); o; o = sub_000EDC20(-1, -1)) {
            if (a->id == o->id && a->kind == o->kind && a->subKind == o->subKind)
                continue;
            sub_000EDEC0(o, &other);
            other.height = _mm_cvtss_f32(_mm_mul_ss(_mm_set_ss(other.height), _mm_set_ss(-1.0f)));
            if ((other.radius != 0.0f || other.height != 0.0f) && sub_000EE2B0(&me, &other, hit))
                return 1;
        }
    }
    return 0;
}

float sub_000CBB70(M1Player *pl);
void  sub_000EDE60(M1Actor *t, float *out);          /* aim point of a body */
void  m1_RaisedPosA1FD0(M1Actor *t, float *out);
void  sub_000262A0(float *p, int a, int b);           /* point the camera at p */
void  sub_000262A0b(float *p, int a, int b);          /* same function; keeps the kind-12 call apart */

/* 0xCC070: aim the camera at the player's selected lock-on target (unless that entry is of
   kind 1 or 6): bodies of kinds 2-5 and 7-9 at their aim point, kind 12 at its raised
   point, anything else at its rig root. */
void m1_LockCamera0CC070(M1Player *pl) {
    float p[4];
    M1Actor *t;
    int i, k;
    p[0] = 0.0f; p[1] = 0.0f; p[2] = 0.0f; p[3] = 0.0f;
    if (!pl->lockCount)
        return;
    i = pl->lockOrder[pl->lockSel];
    k = pl->lockKind[i];
    if (k == 6 || k == 1)
        return;
    sub_000CBB70(pl);
    t = pl->lockTarget[pl->lockOrder[pl->lockSel]];
    switch (t->kind) {
    case 2: case 3: case 4: case 5: case 7: case 8: case 9:
        sub_000EDE60(t, p);
        sub_000262A0(p, 0, 0);
        return;
    case 12:
        m1_RaisedPosA1FD0(t, p);
        sub_000262A0b(p, 0, 0);
        return;
    default:
        sub_000262A0(t->rig->root, 0, 0);
        return;
    }
}
