/* Area b10, file 8: hit-box search (0x00113670). Names inferred. */
#include <stdint.h>

typedef struct B10Item8 { int32_t joint; uint8_t _4[8]; } B10Item8;
typedef struct B10Ent8 { int32_t id; int32_t n; B10Item8 *items; } B10Ent8;
typedef struct B10Tgt8 {
    uint8_t _0[4]; int32_t kind; uint8_t _8[0x60 - 8]; float pos60[4]; uint8_t _70[0x30];
    float offA0[4]; float sizeB0[2];
} B10Tgt8;
typedef struct B10Res8 { uint8_t _0[0x14]; uint8_t *h14; } B10Res8;
typedef struct B10Ob8 { uint8_t _0[0x20]; void *joint20; uint8_t _24[0x0C]; B10Res8 *res30; } B10Ob8;
typedef struct B10Ai8 {
    uint8_t _0[0x30]; B10Ent8 *boxes30; uint8_t _34[0xF8 - 0x34]; int32_t targetKind;
    uint8_t _fc[0x104 - 0xFC]; B10Tgt8 *target;
} B10Ai8;
typedef struct B10Sph8 { float s0; float c[3]; float r; } B10Sph8;
typedef struct B10Box8 { float t0; float pos[4]; float size[2]; } B10Box8;

extern uint8_t b10_tgt41FEC0[];
void  sub_000F5D40(float *d, const void *s);
void  sub_001ADAF0(float *d, const float *a, const float *b);
void  sub_000C4250(void *tgt, float *pos, float *size);
void *sub_0001D0F0(B10Ob8 *o, int joint);
void  sub_000EEBC0(void *h, B10Item8 *it, float *m);
void  sub_000EE3B0(void *joint, float *m, float *out);
int   sub_000EE2B0(B10Sph8 *s, B10Box8 *b, int k);

/* 0x00113670: for actor o's AI a (target kind 1: the target object; Jack's box when the
   target is kind 1, the object's own box for kind 13), find box set `id` in a's box list
   and return the index of the first box (sphere on its joint) that touches the target
   box under rule k, or -1. Target kind 2 and empty sizes give -1. */
int b10_HitBoxFind113670(B10Ob8 *o, B10Ai8 *a, int id, int k)
{
    B10Box8 b;
    B10Sph8 s;
    float m[6];
    float sz[2];
    B10Ent8 *e;
    B10Item8 *it;
    B10Tgt8 *t;
    void *jt;
    int i, j, off;

    if (!o || !a || !a->boxes30)
        return -1;
    switch (a->targetKind) {
    case 1:
        t = a->target;
        switch (t->kind) {
        case 1:
            sub_000C4250(b10_tgt41FEC0, b.pos, sz);
            b.size[0] = sz[0];
            b.size[1] = sz[1];
            break;
        case 13:
            sub_001ADAF0(b.pos, t->pos60, t->offA0);
            b.size[0] = t->sizeB0[0];
            b.size[1] = t->sizeB0[1];
            break;
        default:
            return -1;
        }
        break;
    case 2:
        sub_000F5D40(b.pos, (uint8_t *)a + 0x104);
        return -1;
    }
    if (b.size[0] == 0.0f)
        return -1;
    if (b.size[1] == 0.0f)
        return -1;
    e = a->boxes30;
    if (e->id < 0)
        return -1;
    for (i = 0; e->id != id; ) {
        e++;
        i++;
        if (e->id < 0)
            return -1;
    }
    e = &a->boxes30[i];
    if (!e || e->n <= 0)
        return -1;
    for (j = 0, off = 0; j < e->n; j++, off += 12) {
        it = (B10Item8 *)((uint8_t *)e->items + off);
        jt = sub_0001D0F0(o, it->joint);
        if (!jt)
            jt = o->joint20;
        sub_000EEBC0(*(void **)(o->res30->h14 + 0xD8), it, m);
        sub_000EE3B0(jt, m, s.c);
        if (s.r != 0.0f && sub_000EE2B0(&s, &b, k) == 1)
            return j;
    }
    return -1;
}
