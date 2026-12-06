/* Area m1, file 668: unit setup for a small enemy (0x0010A7A0). Names inferred. */
#include <stdint.h>

typedef struct M1UsO668 {
    uint8_t  unk000[0xC];
    uint32_t flags0C;           /* +0x0C */
    uint8_t  unk010[0x50 - 0x10];
    float    rowA50[4];         /* +0x50 */
    float    rowB60[4];         /* +0x60 */
    float    scale70[4];        /* +0x70 */
    uint8_t  unk080[0xA4 - 0x80];
    float    fA4;               /* +0xA4 */
    uint8_t  unk0A8[8];
    float    fB0, fB4;          /* +0xB0 */
    uint8_t  unk0B8[0xD0 - 0xB8];
    int32_t  iD0;               /* +0xD0 */
    uint8_t  unk0D4[0xE8 - 0xD4];
    float    fE8;               /* +0xE8 */
    int32_t  iEC, iF0, iF4;     /* +0xEC */
    uint8_t  unk0F8[4];
    float    fFC;               /* +0xFC */
    uint8_t  unk100[0xC];
    float    f10C;              /* +0x10C */
    uint8_t  unk110[8];
    int32_t  i118, i11C, i120, i124;    /* +0x118 */
} M1UsO668;
typedef struct M1UsG668 {
    uint8_t unk00[0x14];
    int32_t n14;                /* +0x14 */
    float   f18;                /* +0x18 */
    uint8_t unk1C[4];
    void   *tbl20;              /* +0x20 */
    void  (*fn24)(void);        /* +0x24 */
    void  (*fn28)(void);        /* +0x28 */
    void  (*fn2C)(void);        /* +0x2C */
} M1UsG668;
typedef struct M1UsC668 {
    uint8_t unk000[0x4C];
    int32_t i4C;                /* +0x4C */
    uint8_t unk050[4];
    float   f54, f58;           /* +0x54 */
    uint8_t unk05C[8];
    int32_t i64;                /* +0x64 */
    uint8_t unk068[4];
    int32_t state6C;            /* +0x6C */
    uint8_t unk070[4];
    void   *tbl74, *tbl78, *tbl7C;  /* +0x74 */
    uint8_t unk080[0xC];
    float   f8C;                /* +0x8C */
    int32_t i90, i94;           /* +0x90 */
    uint8_t unk098[0x14];
    int32_t iAC, iB0;           /* +0xAC */
    uint8_t unk0B4[0x20];
    float   fD4;                /* +0xD4 */
    float   vD8[4];             /* +0xD8 */
    float   vE8[4];             /* +0xE8 */
} M1UsC668;
extern uint8_t m1_ctlTbl3197C0[], m1_ctlTbl319830[], m1_ctlTbl3198A0[];
void *sub_0001D960(void *o, int32_t slot);
int   sub_0001BC40(void *o);
void  sub_000EE270(void *g);
void  sub_000F3AA0(void *c);
void  sub_000F3B70(void *o, int32_t k);
void  sub_000F3BB0(void *o, int32_t a, int32_t b);
void  sub_000F3D10(void *o, void *s, int32_t k);
int   aab_Rand(void);
void  m1_GrpFn10A230(void);
void  m1_GrpFn10A2F0(void);
void  m1_GrpFn10A420(void);

/* 0x0010A7A0: set up unit o (regargs: o=ESI): flags (clear 2, set 1 and
   0x100), identity rows and unit scale, size/reach fields, group callbacks
   0x10A230/0x10A2F0/0x10A420, controller tables 0x3197C0/0x319830/0x3198A0
   with 20 hit points, a random fall speed of -9..-18 and cleared vectors;
   then state 0 unless already there. */
void m1_UnitSetup10A7A0(M1UsO668 *o)
{
    M1UsG668 *g = (M1UsG668 *)sub_0001D960(o, 0xD);
    M1UsC668 *c = (M1UsC668 *)sub_0001D960(o, 5);
    M1UsC668 *s;

    o->flags0C = (o->flags0C & ~2u) | 1;
    o->rowB60[2] = 0.0f;
    o->rowB60[1] = 0.0f;
    o->rowB60[0] = 0.0f;
    o->rowB60[3] = 1.0f;
    o->rowA50[2] = 0.0f;
    o->rowA50[1] = 0.0f;
    o->rowA50[0] = 0.0f;
    o->rowA50[3] = 1.0f;
    o->scale70[2] = 1.0f;
    o->scale70[1] = 1.0f;
    o->scale70[0] = 1.0f;
    o->scale70[3] = 1.0f;
    o->i124 = 1;
    o->iD0 = sub_0001BC40(o);
    o->fB0 = 4.0f;
    o->iF4 = 1;
    o->i11C = 1;
    o->fB4 = -12.0f;
    o->fA4 = -2.0f;
    o->iEC = 0;
    o->fE8 = 2.5f;
    o->iF0 = 2;
    o->i118 = 0;
    o->fFC = -20.0f;
    o->f10C = 2.5f;
    o->i120 = 2;
    o->flags0C |= 0x100;
    sub_000EE270(g);
    g->fn24 = m1_GrpFn10A230;
    g->fn28 = m1_GrpFn10A2F0;
    g->fn2C = m1_GrpFn10A420;
    g->tbl20 = 0;
    g->n14 = 3;
    g->f18 = -4.0f;
    sub_000F3AA0(c);
    c->i4C = 1;
    c->f58 = 20.0f;
    c->f54 = 20.0f;
    c->i64 = 0;
    c->tbl74 = m1_ctlTbl3197C0;
    c->tbl78 = m1_ctlTbl319830;
    c->tbl7C = m1_ctlTbl3198A0;
    sub_000F3B70(o, 0);
    sub_000F3BB0(o, 0, 0);
    c->f8C = 0.0f;
    c->i90 = 0;
    c->i94 = 0;
    c->iAC = 0;
    c->iB0 = 0;
    c->fD4 = ((float)aab_Rand() * 3.05185094e-05f + 1.0f) * -9.0f;
    c->vD8[0] = 0.0f;
    c->vD8[1] = 0.0f;
    c->vD8[2] = 0.0f;
    c->vD8[3] = 1.0f;
    c->vE8[0] = 0.0f;
    c->vE8[1] = 0.0f;
    c->vE8[2] = 0.0f;
    c->vE8[3] = 1.0f;
    s = (M1UsC668 *)sub_0001D960(o, 5);
    if (s->state6C != 0)
        sub_000F3D10(o, s, 0);
}
