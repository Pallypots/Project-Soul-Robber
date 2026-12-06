/* Area m1, file 678: spawn an object from the template pool (0xEC880). Names inferred. */
#include <stdint.h>

/* Pool object / template (0x150 bytes each). */
typedef struct M1Po678 {
    uint8_t  unk000[8];
    int32_t  kind08;        /* +0x08 template kind */
    uint32_t flags0C;       /* +0x0C bit 0 in use */
    int32_t  i10;           /* +0x10 */
    uint8_t  unk014[0x20 - 0x14];
    void    *mat20;         /* +0x20 world matrix */
    uint8_t  unk024[0x28 - 0x24];
    void    *mat28;         /* +0x28 copy of the world matrix */
    uint8_t  unk02C[0x30 - 0x2C];
    struct M1Pa678 *parts30; /* +0x30 */
    uint8_t  unk034[0x50 - 0x34];
    float    rot50[4];      /* +0x50 */
    float    pos60[4];      /* +0x60 */
    float    scale70[4];    /* +0x70 */
    float    v80[4];        /* +0x80 */
    uint8_t  unk090[0x14C - 0x90];
    int32_t  i14C;          /* +0x14C */
} M1Po678;
typedef struct M1Pa678 { uint8_t unk00[0x14]; void *passes14; } M1Pa678;
/* Per-object draw record (0x30 bytes). */
typedef struct M1Dr678 {
    uint8_t  unk00[0x10];
    void    *fn10;          /* +0x10 */
    void    *fn14;          /* +0x14 */
    float    f18;           /* +0x18 */
    int32_t  i1C, i20, i24, i28, i2C;
} M1Dr678;
/* Free-list entry (0x10 bytes). */
typedef struct M1Sl678 { uint8_t unk00[8]; int32_t used08; M1Po678 *obj0C; } M1Sl678;
typedef struct M1Cnt678 { int32_t n00; } M1Cnt678;
extern M1Cnt678 *m1_pool3F59D0;        /* template count */
extern M1Po678  *aec_3F59D4;           /* 0x003F59D4 templates */
extern M1Cnt678 *m1_pool3F59D8;        /* object count */
extern M1Po678  *m1_objs3F59DC;        /* 0x003F59DC objects */
extern M1Dr678  *m1_pool3F59E0;        /* draw records */
extern const int32_t m1_kindRun277F60[48];   /* 0x00277F60 objects per kind */
extern M1Sl678   m1_slots3F57C0[32];   /* 0x003F57C0 */
extern uint8_t   m1_list3F59C0[];
extern void     *a80_ctx42C8E4;
void sub_00022380(M1Po678 *d, M1Po678 *tmpl, void *ctx);
void sub_0001D8B0(M1Dr678 *r, int k);
void sub_0001D8D0(M1Po678 *o, M1Dr678 *r);
int  sub_001784D0();
int  sub_00183200();
void sub_000F5D40(void *d, const void *s);           /* 16-byte copy */
void sub_0003D880(void *list, M1Sl678 *e);
void sub_0001E9B0(void *ctx, M1Po678 *o, int a, int b, int c);
void sub_0001EBF0(M1Po678 *o, int k);
void r4e_MatIdentity(float *m);                      /* 0x001AD940 */
void sub_001ADBF0(float *d, const float *m, const float *v);   /* rotate by euler angles */
void sub_001AE010(void *d, const float *m, const float *t);    /* matrix with translation */
void sub_001ADA40(void *d, const void *s);           /* matrix copy */
void sub_001B2490(void *p);
void sub_0001D610(M1Po678 *o);

/* Objects per kind; 0 outside the table. */
static int m1_KindRun678(int kind)
{
    return (kind >= 0 && kind < 0x30) ? m1_kindRun277F60[kind] : 0;
}

/* 0xEC880: spawn an object of kind (0..0x30) at pos with rotation rot (either may be
   0 for the origin / no turn): find its template, then the first free run of objects
   (stepping by the kind's run length), copy the template into each object of the run
   with a fresh draw record, mark the first in use, take a free slot (hangs when none),
   attach and register it, build its matrix from scale, rotation and position, copy it
   to the second matrix, run its passes and show it. Returns the object or 0. Hangs
   while the pool is not set up. Stack args (kind pos rot k). */
M1Po678 *m1_Spawn0EC880(int kind, const float *pos, const float *rot, int k)
{
    M1Po678 *objs, *tmpl, *o, *q;
    M1Dr678 *r;
    M1Sl678 *s;
    uint32_t * volatile t;  /* keeps the +0x14-based record walk */
    float *v;
    float m[16];
    int n, i, j, run;

    objs = m1_objs3F59DC;
    if (objs == 0)
        for (;;);
    if (kind < 0)
        return 0;
    if (kind > 0x30)
        return 0;
    run = m1_KindRun678(kind);
    n = m1_pool3F59D0->n00;
    for (i = 0; i < n; i++)
        if (aec_3F59D4[i].kind08 == kind)
            break;
    if (i == n)
        return 0;
    tmpl = &aec_3F59D4[i];
    n = m1_pool3F59D8->n00;
    for (j = 0; j < n; j += run)
        if (!(objs[j].flags0C & 1))
            break;
    if (j == n)
        return 0;
    o = &objs[j];
    q = o;
    t = (uint32_t *)&m1_pool3F59E0[j].fn14;   /* walks the records at +0x14 */
    for (i = 0; i < m1_KindRun678(kind); i++) {
        r = (M1Dr678 *)(t - 5);
        sub_00022380(q, tmpl, a80_ctx42C8E4);
        sub_0001D8B0(r, 0xC);
        sub_0001D8D0(o, r);
        t[-1] = (uint32_t)sub_001784D0;
        t[0] = (uint32_t)sub_00183200;
        *(float *)&t[1] = 0.0f;
        t[2] = 0;
        t[3] = 0;
        t[4] = 0;
        t[5] = 0;
        t[6] = 0;
        q++;
        t += 12;
    }
    o->flags0C |= 1;
    o->i10 = 0;
    o->v80[0] = 0.0f;
    o->v80[1] = 0.0f;
    o->v80[2] = 0.0f;
    o->v80[3] = 1.0f;
    v = o->pos60;
    if (pos) {
        sub_000F5D40(v, pos);
    } else {
        v[0] = 0.0f;
        v[1] = 0.0f;
        v[2] = 0.0f;
        v[3] = 1.0f;
    }
    v = o->rot50;
    if (rot) {
        sub_000F5D40(v, rot);
    } else {
        v[0] = 0.0f;
        v[1] = 0.0f;
        v[2] = 0.0f;
        v[3] = 1.0f;
    }
    for (i = 0; i < 32; i++) {
        s = &m1_slots3F57C0[i];
        if (s->used08 == 0 && s->obj0C == 0)
            goto found;
    }
    for (;;);
found:
    s->obj0C = o;
    sub_0003D880(m1_list3F59C0, s);
    sub_0001E9B0(a80_ctx42C8E4, o, o->i14C, 5, 0x11);
    sub_0001EBF0(o, k);
    r4e_MatIdentity(m);
    m[0] = o->scale70[0];
    m[5] = o->scale70[1];
    m[10] = o->scale70[2];
    sub_001ADBF0(m, m, o->rot50);
    sub_001AE010(o->mat20, m, o->pos60);
    if (o->mat28)
        sub_001ADA40(o->mat28, o->mat20);
    if (o->parts30 && o->parts30->passes14)
        sub_001B2490(o->parts30->passes14);
    sub_0001D610(o);
    return o;
}
