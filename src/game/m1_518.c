/* Area m1, file 518: unit setup (register-argument callers per docs/verification.md). Names inferred. */
#include <stdint.h>

typedef struct M1Unit518 {
    uint8_t unk000[4];
    int32_t id04;              /* +0x04 */
    int32_t kind08;            /* +0x08 */
    uint32_t flags0C;          /* +0x0C */
    uint8_t unk010[0x50 - 0x10];
    float   rowA50[4];         /* +0x50 */
    float   rowB60[4];         /* +0x60 */
    float   scale70[4];        /* +0x70 */
    uint8_t unk080[0xA4 - 0x80];
    float   fA4;               /* +0xA4 */
    uint8_t unk0A8[0xB0 - 0xA8];
    float   fB0, fB4;          /* +0xB0 */
    uint8_t unk0B8[0xD0 - 0xB8];
    int32_t iD0;               /* +0xD0 */
    void  (*onFreeD4)(void);   /* +0xD4 */
    uint8_t unk0D8[0xDC - 0xD8];
    float   fDC;               /* +0xDC */
    uint8_t unk0E0[0xE8 - 0xE0];
    float   fE8;               /* +0xE8 */
    int32_t iEC, iF0, iF4;     /* +0xEC */
    uint8_t unk0F8[0xFC - 0xF8];
    float   fFC;               /* +0xFC */
    uint8_t unk100[0x118 - 0x100];
    int32_t i118, i11C, i120, i124; /* +0x118 */
} M1Unit518;

typedef struct M1Grp518 {
    uint8_t unk00[0x14];
    int32_t n14;               /* +0x14 */
    float   f18, f1C;          /* +0x18 */
    void   *tbl20;             /* +0x20 */
    void  (*fn24)(void);       /* +0x24 */
    void  (*fn28)(void);       /* +0x28 */
    void  (*fn2C)(void);       /* +0x2C */
} M1Grp518;

typedef struct M1Ctl518 {
    uint8_t unk000[0x4C];
    int32_t i4C;               /* +0x4C */
    uint8_t unk050[0x54 - 0x50];
    float   f54, f58;          /* +0x54 */
    uint8_t unk05C[0x64 - 0x5C];
    int32_t i64;               /* +0x64 */
    uint8_t unk068[0x74 - 0x68];
    void   *tbl74, *tbl78, *tbl7C; /* +0x74 */
    uint8_t unk080[0xD0 - 0x80];
    int32_t iD0, iD4;          /* +0xD0 */
    float   fD8, fDC;          /* +0xD8 */
    int32_t iE0, iE4;          /* +0xE0 */
    uint8_t unk0E8[0x14C - 0xE8];
    int32_t i14C[4];           /* +0x14C */
    float   f15C[4];           /* +0x15C */
    uint8_t unk16C[0x17C - 0x16C];
    int32_t i17C, i180;        /* +0x17C */
    float   f184;              /* +0x184 */
} M1Ctl518;

extern float m1_scl319D64[12];
extern uint8_t m1_grpTbl319A98[], m1_ctlTbl319F68[], m1_ctlTbl319FC8[], m1_ctlTbl31A028[];
void *sub_0001D960(void *o, int32_t slot);
void  sub_000F3B00(void *o, int32_t f);
int   sub_0001BC40(void *o);
void  sub_00102FA0(void);
void  sub_0001EEC0(void *o, float k);
void  sub_000EE270(void *c);
void  sub_0010F260(void);
void  sub_0010F390(void);
void  sub_0010F730(void);
void  sub_000F3AA0(void *c);
float sub_00171D50(int32_t id, int32_t kind, int32_t z);
int   sub_000E0770(void);
void  sub_000F3B70(void *o, int32_t k);
void  sub_000F3D10(void *o, void *fx, int32_t k);

/* 0x0010FA80: unit setup (o=EAX): find parts 0xD and 5, flags (clear 2, set 1), 0xF3B00 0xC0, scale by kind
 * (1, 14, 15 from table 0x319D64), identity-ish rows, size and reach fields scaled, free hook 0x102FA0, f184 =
 * 3.5, group callbacks 0x10F260/0x10F390/0x10F730, controller tables 0x319F68/0x319FC8/0x31A028, mode by kind
 * (1 -> 0, 14 -> 2, 15 -> 1) and cleared counters. */
void m1_UnitSetup10FA80(M1Unit518 *o)
{
    M1Grp518 *g = (M1Grp518 *)sub_0001D960(o, 0xD);
    M1Ctl518 *c = (M1Ctl518 *)sub_0001D960(o, 5);
    float s;
    float r;
    o->flags0C = (o->flags0C & ~2u) | 1;
    sub_000F3B00(o, 0xC0);
    switch (o->kind08) {
    case 1:  s = m1_scl319D64[0]; break;
    case 14: s = m1_scl319D64[4]; break;
    case 15: s = m1_scl319D64[8]; break;
    }
    o->rowB60[2] = 0.0f;
    o->rowB60[1] = 0.0f;
    o->rowB60[0] = 0.0f;
    o->rowA50[2] = 0.0f;
    o->rowA50[1] = 0.0f;
    o->rowA50[0] = 0.0f;
    o->rowB60[3] = 1.0f;
    o->rowA50[3] = 1.0f;
    o->scale70[2] = s;
    o->scale70[1] = s;
    o->scale70[0] = s;
    o->scale70[3] = 1.0f;
    o->i124 = 1;
    o->iD0 = sub_0001BC40(o);
    o->fB0 = s * 23.900002f;
    o->fB4 = s * -30.0f;
    o->fA4 = s * 0.0f;
    o->fE8 = s * 27.9f;
    o->fFC = s * -15.0f;
    o->onFreeD4 = sub_00102FA0;
    o->iEC = 0;
    o->fDC = s * -32.0f;
    o->iF0 = 2;
    o->iF4 = 2;
    o->i118 = 0;
    o->i11C = 1;
    o->i120 = 2;
    c->f184 = 3.5f;
    sub_0001EEC0(o, 3.5f);
    c->i17C = 1;
    c->i180 = 1;
    sub_000EE270(g);
    g->fn24 = sub_0010F260;
    g->fn28 = sub_0010F390;
    g->fn2C = sub_0010F730;
    g->tbl20 = m1_grpTbl319A98;
    g->n14 = 3;
    g->f18 = s * -20.0f;
    g->f1C = s * -33.0f;
    sub_000F3AA0(c);
    c->i4C = 1;
    c->f54 = c->f58 = sub_00171D50(o->id04, o->kind08, 0);
    c->i64 = sub_000E0770();
    c->tbl74 = m1_ctlTbl319F68;
    c->tbl78 = m1_ctlTbl319FC8;
    c->tbl7C = m1_ctlTbl31A028;
    sub_000F3B70(o, 0);
    sub_000F3D10(o, sub_0001D960(o, 5), 0);
    c->iD0 = 0;
    c->fD8 = s;
    c->fDC = s;
    switch (o->kind08) {
    case 1:  c->iD4 = 0; break;
    case 14: c->iD4 = 2; break;
    case 15: c->iD4 = 1; break;
    }
    c->iE0 = 0;
    c->i14C[0] = 0;
    c->i14C[1] = 0;
    c->i14C[2] = 0;
    c->i14C[3] = 0;
    c->iE4 = -1;
    c->f15C[0] = 0.0f;
    c->f15C[1] = 0.0f;
    c->f15C[2] = 0.0f;
    c->f15C[3] = 0.0f;
}
