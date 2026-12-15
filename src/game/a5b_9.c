/* Area a5b, file 9: debug object menu row handler (0x0005D620). Names inferred. */
#include "a5b.h"

/* Per-file views. */
typedef struct A5bDVar { const char *name00; uint8_t unk04[0x24 - 4]; } A5bDVar;   /* one menu variable */
typedef struct A5bDVarSet { uint8_t unk00[8]; A5bDVar *vars08; } A5bDVarSet;
typedef struct A5bDMenu {
    uint8_t unk00[4];
    int32_t cur04;              /* selected row */
    int32_t count08;            /* rows */
    int32_t top0C;              /* first row shown */
    int32_t shown10;            /* rows shown */
    uint8_t unk14[4];
    int32_t x18, y1C;
    uint8_t unk20[8];
    int32_t pad28;
    uint8_t unk2C[0x38 - 0x2C];
    A5bDVarSet *set38;
} A5bDMenu;
typedef struct A5bDEnt { int32_t unk00; float val04; int32_t obj08; int32_t part0C; int32_t unk10; } A5bDEnt;
typedef struct A5bDPos { float x00, y04, z08, w0C; int32_t v10, v14; uint8_t unk18[0xC]; int32_t v24; float v28; uint8_t unk2C[4]; } A5bDPos;
typedef struct A5bDBase {
    uint32_t flags00;
    float    val04;
    uint8_t  unk08[8];
    A5bDEnt  ent10[16];
    A5bDPos  pos150[16];
} A5bDBase;
typedef struct A5bDModel { uint8_t unk000[0x8C]; int32_t kind8C; uint8_t unk090[0xC4 - 0x90]; uint8_t *bones0C4; } A5bDModel;
typedef struct A5bDKid { uint8_t unk00[0x20]; A5bDModel *mdl20; } A5bDKid;
typedef struct A5bDCam { uint8_t unk000[0xDC]; float dist0DC; } A5bDCam;
typedef struct A5bDView { uint8_t unk00[0x14]; A5bDCam *cam14; } A5bDView;
typedef struct A5bDObj {
    uint8_t   unk000[4];
    int32_t   kind004;
    uint8_t   unk008[0x18];
    A5bDModel *mdl020;
    uint8_t   unk024[0xC];
    A5bDView *view030;
    uint8_t   unk034[0x13C - 0x34];
    void     *sel13C;
} A5bDObj;
typedef struct A5bDLight { uint32_t flags00; } A5bDLight;
typedef struct A5bDMat { float m[4][4]; } A5bDMat;
typedef struct A5bDStage {
    uint8_t unk000[0x164];
    float   front164[4];
    float   pos174[4];
    float   off184[4];
} A5bDStage;

extern float      a5b_val3E6044;
extern A5bDLight *a5b_light3E6048;
extern A5bDStage *a5b_stage42C8E4;
extern const char a5b_fmtXyz26CD70[];      /* "X:%7.3f, Y:%7.3f, Z:%7.3f" */
extern const char a5b_fmtStr26CD68[];      /* "%-8s %s" */
extern const char a5b_fmtRot26CD58[];      /* "%-8s rot:[%s]" */
extern const char a5b_fmtM26CD4C[];        /* "%-8s %7.4fm" */
extern const char a5b_fmtDef26CD3C[];      /* "%-8s Default" */
extern const char *const a5b_rotNames2DD7A4[];
extern const char *const a5b_names2DD7B4[];

float sub_0003EB60(void *var);
void  sub_0005ABD0(A5bDObj *o, float v);
void  sub_0003ECD0(void *var, float v, int a, float k, float s, float m);
void  sub_0005AA20(A5bDObj *o);
A5bDKid *sub_0005A760(A5bDObj *o, int part);
int   sub_0001D270(A5bDObj *o);
int   sub_000484F0(void);
void  sub_0003EC90(void *var, int v, int a, int b, int c, int d);
int   sub_00038650(void *d, void *s, int a, float x, float y, int n);
void *sub_0005D400(void *ctx, A5bDMat *m, uint32_t color);
void *sub_0005D510(void *ctx, A5bDMat *m, float v, uint32_t color);
const char *sub_00048500(int v);
void *sub_0003E610(void *ctx, int x, int y, int *px, int *py, int sel, int z, const char *fmt, ...);
void *sub_0003E6D0(void *ctx, int x, int y, int *px, int *py, int sel, A5bDVar *var);
void  sub_0005AB00(A5bDObj *o);
A5bDLight *sub_0005BBD0(int n);
void  sub_0005C2C0(A5bDLight *l, A5bDBase *b);
void  sub_0005BC90b(void *sel, A5bDEnt *e);
void  sub_00048270(void);
int   sub_0003EB10(void *var);
void *sub_0003E460(void *ctx, int x, int y, int *px, int *py, void *m);
void *sub_0003E550(void *ctx, int x, int y, int *px, int *py, void *m);
void *sub_0003E5B0(void *ctx, int x, int y, int *px, int *py, void *m);
void  sub_0007A9D0(void *stage);
void  sub_0003EC30(void *var, int v, int a, int b, int c, int d);
int __fastcall a5b_ChildValueC0(uint8_t *self);
void  sub_001AD7E0(float *d, const float *s);
void  sub_001AE060(void *xf, const float *m);
void  sub_001ADBA0(float *d, const float *s, float k);
void  sub_001ADA40b(void *a, const void *p);
float sub_0003EB60b(void *var);
void *sub_0003E610b(void *ctx, int x, int y, int *px, int *py, int sel, int z, const char *fmt, ...);
void *sub_0003E610c(void *ctx, int x, int y, int *px, int *py, int sel, int z, const char *fmt, ...);
void *sub_0003E610d(void *ctx, int x, int y, int *px, int *py, int sel, int z, const char *fmt, ...);
void  sub_0003ECD0i(void *var, uint32_t v, int a, uint32_t k, uint32_t s, uint32_t m);

/* 0x0005D620: one step of debug object menu row idx: mode 0 refresh, 1 edit (selected
   row only; rows 0..7 edit value, model, part, two ints, pose, speed and distance),
   2 draw, 3 commit, 4 default menu step, 5 apply value. Returns the draw context.
   regargs: idx=EAX obj=EDX it=ESI. */
void *a5b_DbgObjRow5D620(void *ret, int mode, A5bDBase *b, int idx, A5bDObj *obj, A5bDMenu *it)
{
    A5bDMat mtx, m0, m6;
    float v2c[4], v3c[4], v4c[4];
    A5bDEnt *ent;
    A5bDPos *pos;
    A5bDKid *kid;
    A5bDModel *mdl;
    A5bDVar *row;
    void *s;
    int x, y, i, j, part, c;
    A5bDVar *var;
    uint32_t bits, k;

    pos = &b->pos150[idx];
    ent = &b->ent10[idx];
    switch (mode) {
    case 0:
        ret = sub_0003F780(ret, it, 0);
        it->shown10 = it->count08;
        break;
    case 1:
        if (sub_0003F770(it))
            return ret;
        if ((int8_t)sub_0004ECE0(it->pad28) < 0) {
            if (obj) {
                if (obj->sel13C) {
                    sub_0005BE30(obj->sel13C);
                    sub_0005BC90b(obj->sel13C, ent);
                }
            } else {
                if (a5b_light3E6048) {
                    sub_0005BE30(a5b_light3E6048);
                    sub_0005BC50(a5b_light3E6048);
                    a5b_light3E6048 = 0;
                }
                a5b_light3E6048 = sub_0005BBD0(1);
                if (a5b_light3E6048) {
                    sub_0005C2C0(a5b_light3E6048, b);
                    a5b_light3E6048->flags00 |= 1;
                }
            }
        }
        if (sub_0004ECE0(it->pad28) & 0x10)
            sub_00048270();
        break;
    case 2:
        kid = sub_0005A760(obj, sub_0003EB10(&it->set38->vars08[1]));
        part = sub_0003EB10(&it->set38->vars08[2]);
        if (obj) {
            mdl = kid->mdl20;
            switch (mdl->kind8C) {
            case 9:
                sub_001ADA40b(&m0, mdl->bones0C4 + part * 0x180 + 0x40);
                break;
            case 1:
                sub_001ADA40(&m0, mdl->bones0C4 + part * 0x108 + 0x40);
                break;
            }
        } else
            sub_001AD940(&m0);
        s = sub_0005D400(ret, &m0, 0x80808040);
        switch (it->cur04) {
        case 5: case 7:
            sub_001AD940(&m6);
            sub_000F5D40(m6.m[3], pos);
            sub_001AD7C0(&m0, &m0, &m6);
            s = sub_0005D400(s, &m0, 0xFF202040);
            s = sub_0002E8C0(s, 0xB4, 0x40, 0x30803080, 0, 0, a5b_fmtXyz26CD70,
                             (double)m0.m[3][0], (double)m0.m[3][1], (double)m0.m[3][2]);
            s = sub_0005D510(s, &m0, pos->v28, 0x80809040);
            break;
        }
        x = it->x18;
        y = it->y1C;
        s = sub_0003E460(s, x, y, &x, &y, it);
        s = sub_0003E550(s, x, y, &x, &y, it);
        if (it->set38 && it->set38->vars08) {
            row = &it->set38->vars08[it->top0C];
            for (j = it->top0C; j < it->count08; j++, row++) {
                if (j >= it->top0C + it->shown10)
                    break;
                switch (j - 3) {
                case 0:
                    s = sub_0003E610(s, x, y, &x, &y, j == it->cur04, 0, a5b_fmtStr26CD68, row->name00,
                                     sub_00048500(sub_0003EB10(row)));
                    break;
                case 2:
                    s = sub_0003E610(s, x, y, &x, &y, j == it->cur04, 0, a5b_fmtRot26CD58, row->name00,
                                     a5b_rotNames2DD7A4[sub_0003EB10(row)]);
                    break;
                case 3:
                    s = sub_0003E610b(s, x, y, &x, &y, j == it->cur04, 0, a5b_fmtStr26CD68, row->name00,
                                     a5b_names2DD7B4[sub_0003EB10(row)]);
                    break;
                case 4:
                    if (sub_0003EB60(row) > 0.0f)
                        s = sub_0003E610d(s, x, y, &x, &y, j == it->cur04, 0, a5b_fmtM26CD4C, row->name00,
                                         (double)(sub_0003EB60(row) * 0.1f));
                    else
                        s = sub_0003E610c(s, x, y, &x, &y, j == it->cur04, 0, a5b_fmtDef26CD3C, row->name00);
                    break;
                default:
                    s = sub_0003E6D0(s, x, y, &x, &y, j == it->cur04, row);
                    break;
                }
            }
        }
        ret = sub_0003E5B0(s, x, y, &x, &y, it);
        return ret;
    case 5:
        if (obj) {
            a5b_val3E6044 = sub_0003EB60(it->set38->vars08);
            sub_0005ABD0(obj, a5b_val3E6044);
            sub_0007A9D0(a5b_stage42C8E4);
        }
        return ret;
    case 3:
        if (obj)
            sub_0005AB00(obj);
        return ret;
    default:
        ret = sub_0003F780(ret, it, mode);
        return ret;
    }

    for (i = 0; i < it->count08; i++) {
        if (mode == 1 && it->cur04 != i)
            continue;
        switch (i) {
        case 0:
            switch (mode) {
            case 0:
                if (obj) {
                    a5b_val3E6044 = ent->val04;
                    sub_0003ECD0i(it->set38->vars08, *(uint32_t *)&a5b_val3E6044, 0,
                                  *(uint32_t *)&obj->view030->cam14->dist0DC, 0x3F000000, 0x41200000);   /* 0.5f, 10.0f */
                    sub_0005AA20(obj);
                    sub_0005ABD0(obj, a5b_val3E6044);
                    sub_0007A9D0(a5b_stage42C8E4);
                } else {
                    var = it->set38->vars08;
                    bits = *(uint32_t *)&b->val04;
                    k = 0x459C4000;             /* 5000.0f */
                    goto range;
                }
                break;
            case 1:
                c = sub_0003F570(it);
                if (obj) {
                    if (c) {
                        a5b_val3E6044 = sub_0003EB60(it->set38->vars08);
                        sub_0005ABD0(obj, a5b_val3E6044);
                        sub_0007A9D0(a5b_stage42C8E4);
                    }
                    ent->val04 = a5b_val3E6044;
                } else if (c) {
                    a5b_val3E6044 = sub_0003EB60(it->set38->vars08);
                    if (a5b_val3E6044 > 0.0f) {
                        b->flags00 |= 1;
                        b->val04 = a5b_val3E6044;
                    } else {
                        b->flags00 &= ~1u;
                        b->val04 = 0.0f;
                    }
                }
                break;
            }
            break;
        case 1:
            switch (mode) {
            case 0:
                if (obj) {
                    c = sub_0001D270(obj);
                    if (obj->kind004 == 1)
                        c++;
                    sub_0003EC30((void *)&it->set38->vars08[1], ent->obj08, 0, c, 1, 10);
                }
                break;
            case 1:
                if (obj && sub_0003F570(it)) {
                    ent->obj08 = sub_0003EB10(&it->set38->vars08[1]);
                    c = a5b_ChildValueC0((uint8_t *)sub_0005A760(obj, ent->obj08));
                    sub_0003EC30((void *)&it->set38->vars08[2], ent->part0C, 0, c, 1, 10);
                }
                sub_0004ECE0(it->pad28);
                break;
            }
            break;
        case 2:
            switch (mode) {
            case 0:
                if (obj && obj->mdl020) {
                    c = a5b_ChildValueC0((uint8_t *)sub_0005A760(obj, ent->obj08));
                    sub_0003EC30((void *)&it->set38->vars08[2], ent->part0C, 0, c - 1, 1, 10);
                }
                break;
            case 1:
                if (obj)
                    sub_0003F570(it);
                ent->part0C = sub_0003EB10(&it->set38->vars08[2]);
                break;
            }
            break;
        case 3:
            switch (mode) {
            case 0:
                sub_0003EC30((void *)&it->set38->vars08[3], pos->v10, 0, sub_000484F0() - 1, 1, 5);
                break;
            case 1:
                if (sub_0003F570(it))
                    pos->v10 = sub_0003EB10(&it->set38->vars08[3]);
                break;
            }
            break;
        case 4:
            switch (mode) {
            case 0:
                sub_0003EC90(&it->set38->vars08[4], pos->v14, 0, 0xFF, 1, 0x10);
                break;
            case 1:
                if (sub_0003F570(it))
                    pos->v14 = sub_0003EB10(&it->set38->vars08[4]);
                break;
            }
            break;
        case 5:
            switch (mode) {
            case 0:
                sub_0003EC30((void *)&it->set38->vars08[5], 0, 0, 3, 1, 1);
                break;
            case 1:
                sub_0003F570(it);
                if (obj) {
                    kid = sub_0005A760(obj, sub_0003EB10(&it->set38->vars08[1]));
                    part = sub_0003EB10(&it->set38->vars08[2]);
                    mdl = kid->mdl20;
                    switch (mdl->kind8C) {
                    case 9:
                        sub_001ADA40b(&mtx, mdl->bones0C4 + part * 0x180 + 0x40);
                        break;
                    case 1:
                        sub_001ADA40(&mtx, mdl->bones0C4 + part * 0x108 + 0x40);
                        break;
                    }
                } else
                    sub_001AD940(&mtx);
                sub_001AD940(&m0);
                sub_000F5D40(v2c, a5b_stage42C8E4->pos174);
                v2c[1] = 0.0f;
                sub_001AD7E0((void *)v3c, (void *)v2c);
                if (0.001f > sub_001AD9D0(v3c, v2c)) {
                    sub_000F5D40(v2c, a5b_stage42C8E4->front164);
                    v2c[1] = 0.0f;
                    if (a5b_stage42C8E4->pos174[1] > 0.0f)
                        v2c[2] *= -1.0f;
                }
                sub_000385D0(&m0, &m0);
                sub_001AE060(&m6, (const float *)&mtx);
                sub_000F5D40(m6.m[3], v3c);
                sub_00038650(&m0, &m0, 0, 0.005f, 0.01f, 5);
                sub_001AD9B0(v3c, &m6, v3c);
                sub_001ADAF0(&pos->x00, &pos->x00, v3c);
                pos->w0C = 1.0f;
                if (sub_0004ECE0(it->pad28) & 0x400) {
                    if (obj) {
                        pos->z08 = 0.0f;
                        pos->y04 = 0.0f;
                        pos->x00 = 0.0f;
                    } else {
                        sub_001AD7E0((void *)v4c, (void *)a5b_stage42C8E4->pos174);
                        sub_001ADBA0((void *)v4c, (void *)v4c, 50.0f);
                        sub_001ADAF0(&b->pos150[0].x00, v4c, a5b_stage42C8E4->off184);
                        b->pos150[0].w0C = 1.0f;
                    }
                }
                if (sub_0003EF00(&it->set38->vars08[7], it->pad28))
                    pos->v28 = sub_0003EB60(&it->set38->vars08[7]);
                break;
            }
            break;
        case 6:
            switch (mode) {
            case 0:
                sub_0003EC30((void *)&it->set38->vars08[6], pos->v24, 0, 1, 1, 1);
                break;
            case 1:
                if (sub_0003F570(it))
                    pos->v24 = sub_0003EB10(&it->set38->vars08[6]);
                break;
            }
            break;
        case 7:
            switch (mode) {
            case 0:
                var = &it->set38->vars08[7];
                bits = *(uint32_t *)&pos->v28;
                k = 0x447A0000;                 /* 1000.0f */
            range:
                sub_0003ECD0i(var, bits, 0, k, 0x3F800000, 0x41200000);   /* 1.0f, 10.0f */
                break;
            case 1:
                if (sub_0003F570(it))
                    pos->v28 = sub_0003EB60b(&it->set38->vars08[7]);
                break;
            }
            break;
        }
    }
    return ret;
}
