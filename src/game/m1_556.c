/* Area m1, file 556: pooled effect-actor spawn (0x00174690). Names inferred. */
#include <stdint.h>

typedef struct M1Mdl556 { uint8_t unk00[0xC4]; uint8_t *bonesC4; } M1Mdl556;
typedef struct M1Fx556 {
    uint8_t   unk000[8];
    int32_t   kind08;            /* +0x008 */
    uint32_t  flags0C;           /* +0x00C */
    int32_t   i10;               /* +0x010 */
    uint8_t   unk014[0x0C];
    M1Mdl556 *mdl20;             /* +0x020 */
    uint8_t   unk024[0x18];
    struct M1Fx556 *link3C;      /* +0x03C */
    uint8_t   unk040[0x14];
    float     f54;               /* +0x054 */
    uint8_t   unk058[8];
    float     pos60[4];          /* +0x060 */
    float     scale70[4];        /* +0x070 */
    float     q80[4];            /* +0x080 */
    uint8_t   unk090[0x20];
    float     rB0;               /* +0x0B0 */
    uint8_t   unk0B4[0x1C];
    int32_t   iD0;               /* +0x0D0 */
    uint8_t   unk0D4[8];
    float     hDC;               /* +0x0DC */
    uint8_t   unk0E0[8];
    float     rE8;               /* +0x0E8 */
    uint8_t   unk0EC[4];
    int32_t   iF0, iF4;          /* +0x0F0 */
    uint8_t   unk0F8[4];
    float     hFC;               /* +0x0FC */
    uint8_t   unk100[0x1C];
    int32_t   i11C, i120, i124;  /* +0x11C */
    uint8_t   unk128[0x24];
    int32_t   i14C;              /* +0x14C */
} M1Fx556;
typedef struct M1Src556 { uint8_t unk00[8]; int32_t kind08; uint8_t unk0C[0x150 - 0x0C]; } M1Src556;
typedef void (*M1Fn556)(void);
typedef struct M1Trk556 {
    uint8_t  unk00[4];
    M1Fn556  fn04;               /* +0x04 */
    uint8_t  unk08[8];
    M1Fx556 *owner10;            /* +0x10 */
    int32_t  i14, i18, i1C;      /* +0x14 */
    float    f20, f24;           /* +0x20 */
    int32_t  i28;                /* +0x28 */
    float    f2C;                /* +0x2C */
} M1Trk556;
typedef struct M1Ctl556 {
    uint8_t  unk00[0x28];
    float    r28;                /* +0x028 */
    uint8_t  unk2C[0x20];
    int32_t  n4C, sub50;         /* +0x04C */
    float    f54;                /* +0x054 */
    uint8_t  unk58[4];
    uint32_t flags5C;            /* +0x05C */
    uint8_t  unk60[0xC];
    M1Fn556  fn6C;               /* +0x06C */
    float    f70;                /* +0x070 */
    float    q74[4];             /* +0x074 */
    float    q84[4];             /* +0x084 */
    uint8_t  unk94[0x10];
    M1Trk556 trkA4;              /* +0x0A4 (+0xCC is its i28) */
} M1Ctl556;
typedef struct M1Spawn556 { float scale0; int32_t bone4; float r8, rC; int32_t unk10; } M1Spawn556;
typedef void (*M1Cb556)(M1Fx556 *f, M1Ctl556 *c);

extern M1Spawn556 m1_spawnTbl279B60[];
extern M1Fx556  *volatile m1_fxBones3FD7BC;   /* pool */
extern int32_t  *m1_fxModel3FD7B8;            /* pool count */
extern M1Src556 *m1_fxObjs3FD7B4;             /* templates */
extern int32_t  *m1_fxRes3FD7B0;              /* template count */
extern void     *m1_scene42C8E4;
extern M1Cb556   m1_tnDone32B1B4;
extern M1Cb556   m1_tnFail32B1BC;

void sub_00022380(M1Fx556 *f, M1Src556 *s, void *scene);
void sub_0001E9B0(void *scene, M1Fx556 *f, int32_t a, int32_t b, int32_t c);
void sub_0001D470(M1Fx556 *f, int32_t i);
void sub_0001D4B0(M1Fx556 *f, int32_t i);
M1Ctl556 *sub_0001D960(M1Fx556 *f, int32_t kind);
void m1_CtlInit1745D0(M1Ctl556 *c);                    /* regargs: c=ESI */
void sub_001B2150(M1Trk556 *t);
void sub_001B2160(void *bone, M1Trk556 *t);
void m1_HeadTrack1741A0(void);
void sub_00172650(void);
void sub_001724E0(void);
void sub_0001EBF0(M1Fx556 *f, int32_t v);
int  r6c_CamGet(float *a, float *b, float *c);
void sub_000F5D40(float *dst, const float *src);
int32_t sub_0001BC40(M1Fx556 *f);
float m1_PartWorldY172480(M1Fx556 *o, int32_t part);   /* regargs: o=EDI; result in XMM0 */
void m1_ModeKindFlag172400(int32_t k, M1Fx556 *a, M1Ctl556 *b); /* regargs: k=EAX a=ECX b=EDX */
void m1_ApplySetCEFB0(M1Fx556 *f);
void m1_FlagSet0CE590(M1Fx556 *f, int32_t v);
void m1_PlayClip172C90(M1Ctl556 *v, M1Fx556 *o, int32_t clip); /* regargs: v=EAX o=ESI clip=EDI */
int32_t sub_000DE6A0(void);

#define IS_BOSS(k) ((k) >= 16 && (k) <= 20)

/* 0x00174690: spawn a pooled effect actor of kind (0..24).  Waits for the pool,
   refuses a second live copy (except kinds 21/22), finds its template (16-20
   share 16) and a free slot, builds the model, its parts and controller,
   positions it from the camera (or zero), scales it from the spawn table,
   records its part height, sets the mode flag and the boss clip, and starts
   it through the done/fail handlers (by the sign bit of mode). */
M1Fx556 *m1_FxSpawn174690(int32_t kind, int32_t a2, int32_t a3, int32_t mode)
{
    M1Spawn556 *volatile t = &m1_spawnTbl279B60[kind];
    M1Fx556 *f, *p;
    M1Src556 *s;
    M1Ctl556 *c;
    M1Trk556 *k;
    int32_t i, n, tpl, neg, bone, clip;
    float *volatile q;

    while (!m1_fxBones3FD7BC)
        ;
    if (kind < 0 || kind > 24)
        return 0;
    if (kind != 21 && kind != 22) {
        for (i = 0; i < *m1_fxModel3FD7B8; i++)
            if ((m1_fxBones3FD7BC[i].flags0C & 1) && m1_fxBones3FD7BC[i].kind08 == kind)
                return 0;
    }
    tpl = kind;
    if (IS_BOSS(kind))
        tpl = 16;
    n = *m1_fxRes3FD7B0;
    for (i = 0; i < n; i++)
        if (m1_fxObjs3FD7B4[i].kind08 == tpl)
            break;
    if (i == n)
        return 0;
    s = &m1_fxObjs3FD7B4[i];
    n = *m1_fxModel3FD7B8;
    for (i = 0; i < n; i++)
        if (!(m1_fxBones3FD7BC[i].flags0C & 1))
            break;
    if (i == n)
        return 0;
    f = &m1_fxBones3FD7BC[i];
    sub_00022380(f, s, m1_scene42C8E4);
    f->kind08 = kind;
    sub_0001E9B0(m1_scene42C8E4, f, f->i14C, 5, 0x11);
    for (p = f->link3C, i = 0; p; p = p->link3C, i++)
        sub_0001D470(f, i);
    f->i10 = 0x40;
    f->q80[0] = 0.0f;
    f->q80[1] = 0.0f;
    f->q80[2] = 0.0f;
    f->q80[3] = 1.0f;
    c = sub_0001D960(f, 8);
    if (!c)
        for (;;)
            ;
    m1_CtlInit1745D0(c);
    if (!IS_BOSS(f->kind08)) {
        bone = t->bone4;
        k = &c->trkA4;
        sub_001B2150(k);
        k->i14 = 1;
        k->i18 = 1;
        k->fn04 = m1_HeadTrack1741A0;
        k->owner10 = f;
        k->i1C = 0;
        k->f20 = 0.0f;
        k->f24 = 0.0f;
        sub_001B2160(f->mdl20->bonesC4 + bone * 0x180, k);
        k->i28 = 0;
        k->f2C = 0.0f;
    }
    if (IS_BOSS(f->kind08))
        c->fn6C = sub_00172650;
    else
        c->fn6C = sub_001724E0;
    sub_0001EBF0(f, 1);
    neg = (uint32_t)mode >> 31;
    mode &= 0x7FFFFFFF;
    q = c->q84;
    if (r6c_CamGet(c->q74, q, &c->f70)) {
        if (!neg)
            sub_000F5D40(f->pos60, c->q74);
        else
            sub_000F5D40(f->pos60, q);
    } else {
        c->q74[0] = 0.0f; c->q74[1] = 0.0f; c->q74[2] = 0.0f; c->q74[3] = 1.0f;
        q[0] = 0.0f; q[1] = 0.0f; q[2] = 0.0f; q[3] = 1.0f;
    }
    f->f54 = c->f70;
    f->scale70[2] = t->scale0;
    f->scale70[1] = t->scale0;
    f->scale70[0] = t->scale0;
    f->scale70[3] = 0.0f;
    f->flags0C &= ~0x40;
    f->iD0 = sub_0001BC40(f);
    f->rE8 = f->rB0 = t->rC * 10.0f * f->scale70[0];
    f->hFC = f->hDC = m1_PartWorldY172480(f, t->bone4) * f->scale70[0];
    c->r28 = t->r8 * 10.0f * f->scale70[0];
    f->iF0 = 2;
    f->iF4 = 1;
    f->i11C = 1;
    f->i120 = 1;
    m1_ModeKindFlag172400(mode, f, c);
    if (f->kind08 == 1 && (c->flags5C & 0x1000))
        c->fn6C = sub_00172650;
    m1_ApplySetCEFB0(f);
    if (f->kind08 == 1)
        m1_FlagSet0CE590(f, c->trkA4.i28 == 0);
    if (IS_BOSS(f->kind08)) {
        f->i124 = 0;
        f->flags0C &= ~0x80;
        if (f->rB0 > 10.0f)
            f->flags0C &= ~0x20;
        switch (f->kind08) {
        case 16: case 18: clip = 0; break;
        case 17: case 19: case 20: clip = 1; break;
        }
        m1_PlayClip172C90(c, f, clip);
        return f;
    }
    if (f->kind08 == 15) {
        n = sub_000DE6A0();
        for (i = 0; i < n; i++)
            sub_0001D470(f, i);
        for (; i < 5; i++)
            sub_0001D4B0(f, i);
    }
    c->sub50 = 0;
    c->f54 = 0.0f;
    if (!neg) {
        c->n4C = 1;
        m1_tnDone32B1B4(f, c);
    } else {
        c->n4C = 3;
        m1_tnFail32B1BC(f, c);
    }
    return f;
}
