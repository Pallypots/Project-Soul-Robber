/* Area m1, file 729: spawn a flying stepper effect (0x00171820). Names inferred. */
#include <stdint.h>

typedef struct M1FxO729 {           /* 0x150-byte effect object */
    uint8_t  unk000[4];
    int32_t  kind04;                /* +0x004 */
    int32_t  i08;                   /* +0x008 */
    uint32_t flags0C;               /* +0x00C bit 0 live */
    uint8_t  unk010[0x50 - 0x10];
    float    dir50[4];              /* +0x050 */
    float    pos60[4];              /* +0x060 */
    float    scale70[4];            /* +0x070 */
    float    v80[4];                /* +0x080 */
    uint8_t  unk090[0xB0 - 0x90];
    float    fB0, fB4;              /* +0x0B0 */
    uint8_t  unk0B8[0xD0 - 0xB8];
    int32_t  iD0;                   /* +0x0D0 */
    uint8_t  unk0D4[8];
    float    fDC;                   /* +0x0DC */
    uint8_t  unk0E0[8];
    float    fE8;                   /* +0x0E8 */
    uint8_t  unk0EC[4];
    int32_t  iF0;                   /* +0x0F0 */
    uint8_t  unk0F4[8];
    float    fFC;                   /* +0x0FC */
    uint8_t  unk100[0x11C - 0x100];
    int32_t  i11C;                  /* +0x11C */
    uint8_t  unk120[0x150 - 0x120];
} M1FxO729;
typedef struct M1FxT729 {           /* task returned by 0x0001D960 */
    uint8_t  unk00[0x10];
    uint8_t  link10[0x14];          /* +0x10 */
    int32_t  i24;                   /* +0x24 */
    float    f28, f2C;              /* +0x28 */
    uint8_t  unk30[4];
    void    *fn34, *fn38, *fn3C;    /* +0x34 */
    uint8_t  unk40[8];
    int32_t  i48, i4C;              /* +0x48 */
    int32_t  i50, i54;              /* +0x50 */
    float    f58;                   /* +0x58 */
    float    v5C[4];                /* +0x5C */
    int32_t  size6C;                /* +0x6C */
    float    f70, f74;              /* +0x70 */
} M1FxT729;
typedef struct M1FxSrc729 { int32_t kind08pad[2]; int32_t kind08; uint8_t unk0C[0x150 - 0xC]; } M1FxSrc729;

extern int32_t   *m1_fxRes3F92E8;   /* -> count */
extern M1FxSrc729 *m1_fxBones3F92EC;
extern int32_t   *m1_fxModel3F92F8; /* -> count */
extern M1FxO729  *m1_fxBones3F92FC;

void      sub_0016FE00(M1FxSrc729 *s);
M1FxT729 *sub_0001D960(M1FxO729 *o, int kind);
void      sub_000EE270(void *link);
int       sub_0001BC40(M1FxO729 *o);
void      sub_000F5D40(float *dst, const float *src);
int       b16_Stop1EB80(void);
int       m1_StepperTick170C70(void);
int       m1_HitReact171670(void);

/* 0x00171820: waits for the effect objects, then for size 0..2 (and a
   null first argument) takes the first kind-5 source and the first free
   effect object, sets it to kind 9 at pos facing dir, scaled 1 + size/2,
   and attaches its stepper task (handlers 0x16FC90/0x170C70/0x171670).
   Returns the object, or 0. */
M1FxO729 *m1_FxSpawn171820(void *a0, const float *pos, const float *dir, int size)
{
    volatile int vs;            /* keeps the separate 0/1/2 tests */
    M1FxSrc729 *src;
    M1FxO729 *o;
    M1FxT729 *t;
    int i, j, n;
    float s;

    while (!*(M1FxO729 *volatile *)&m1_fxBones3F92FC)   /* re-read each pass like the original */
        ;
    vs = size;
    if (vs != 0 && vs != 1 && vs != 2)
        return 0;
    if (a0)
        return 0;
    n = *m1_fxRes3F92E8;
    for (i = 0; i < n; i++)
        if (m1_fxBones3F92EC[i].kind08 == 5)
            break;
    if (i == n)
        return 0;
    src = &m1_fxBones3F92EC[i];
    n = *m1_fxModel3F92F8;
    for (j = 0; j < n; j++)
        if (!(m1_fxBones3F92FC[j].flags0C & 1))
            break;
    if (j == n)
        return 0;
    o = &m1_fxBones3F92FC[j];
    sub_0016FE00(src);
    o->kind04 = 9;
    o->i08 = 0;
    o->v80[0] = 0.0f;
    o->v80[1] = 0.0f;
    o->v80[2] = 0.0f;
    o->v80[3] = 1.0f;
    if (pos)
        sub_000F5D40(o->pos60, pos);
    if (dir)
        sub_000F5D40(o->dir50, dir);
    s = (float)size * 0.5f + 1.0f;
    o->scale70[2] = s;
    o->scale70[1] = s;
    o->scale70[0] = s;
    o->scale70[3] = 1.0f;
    t = sub_0001D960(o, 0xB);
    sub_000EE270(t->link10);
    t->fn34 = (void *)b16_Stop1EB80;
    t->fn38 = (void *)m1_StepperTick170C70;
    t->fn3C = (void *)m1_HitReact171670;
    t->i24 = 2;
    t->f28 = o->scale70[0] * -4.0f;
    t->f2C = o->scale70[0] * -12.0f;
    t->i48 = -1;
    t->i4C = 0;
    t->v5C[0] = 0.0f;
    t->v5C[1] = 0.0f;
    t->v5C[2] = 0.0f;
    t->v5C[3] = 1.0f;
    t->size6C = size;
    t->f70 = o->scale70[0] * 10.0f;
    t->f74 = o->scale70[0] * 100.0f;
    o->iD0 = sub_0001BC40(o);
    o->fB0 = o->scale70[0] * 3.0f;
    o->fE8 = o->fB0;
    o->fDC = o->scale70[0] * -3.2f;
    o->fFC = o->scale70[0] * -6.4f;
    o->i11C = 1;
    o->fB4 = o->scale70[0] * -8.0f;
    o->iF0 = 2;
    t->i50 = 1;
    t->i54 = 0;
    t->f58 = 0.0f;
    return o;
}
