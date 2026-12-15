/* Area a5b, file 11: debug motion sequence menu (0x0005AC80). Names inferred. */
#include "a5b.h"

/* Per-file views. */
typedef struct A5bSVar { const char *name00; uint8_t unk04[0x24 - 4]; } A5bSVar;
typedef struct A5bSVarSet { uint8_t unk00[8]; A5bSVar *vars08; } A5bSVarSet;
typedef struct A5bSMenu {
    uint8_t unk00[4];
    int32_t cur04;
    int32_t count08;
    int32_t top0C;
    int32_t shown10;
    int32_t busy14;
    int32_t x18, y1C;
    uint8_t unk20[8];
    int32_t pad28;
    uint8_t unk2C[4];
    void   *page30;
    uint8_t unk34[4];
    A5bSVarSet *set38;
} A5bSMenu;
typedef struct A5bSSeqs { uint8_t unk00[8]; int32_t cur08; int32_t n0C; } A5bSSeqs;
typedef struct A5bSSeq { uint8_t unk00[4]; int32_t id04; } A5bSSeq;
typedef struct A5bSObj { uint8_t unk00[0x30]; A5bSSeqs *seqs30; } A5bSObj;
typedef struct A5bSStage { uint8_t unk000[0x1E8]; void *objs1E8; } A5bSStage;

extern A5bSStage *a5b_stageS42C8E4;
extern int32_t a5b_objA3E4B50, a5b_objB3E4B4C;
extern A5bSObj *a5b_sel3E4B38;
extern void (*a5b_seqFn3E4B54)(int save, A5bSObj **o);
extern void (*a5b_seqFnB3E4B54)(int save, A5bSObj **o);   /* same pointer */
extern const char a5b_strRescan26CA24[];   /* "Rescan ?" */
extern const char a5b_strSave26CA14[];     /* "Save seq list?" */
extern const char a5b_fmtHex26CA08[];      /* "%-8s 0x%x" */
extern const char a5b_fmtNone26CA00[];     /* "%-8s --" */
extern const char a5b_fmtMotion26C9F0[];   /* "motion: 0x%02x" */

A5bSObj *sub_0001D080(void *objs, int a, int b);
int32_t *sub_00083140(A5bSSeqs *s, int idx);
void  sub_0005AB70(A5bSObj *o, int seq);
void  sub_0005AA20(void *o);
void  sub_0005AB00(void *o);
void  sub_0003FA20(void *page, int a, const char *msg);
void  sub_0003EC90(void *var, int v, int a, int b, int c, int d);
void  sub_0003EC30(void *var, int v, int a, int b, int c, int d);
int   sub_0003EB10(void *var);
void  sub_0007A9D0(void *stage);
void  sub_0007A9D0b(void *stage);
void  sub_0007A9D0c(void *stage);
void  sub_0007A9D0d(void *stage);
void *sub_0003E460(void *ctx, int x, int y, int *px, int *py, void *m);
void *sub_0003E550(void *ctx, int x, int y, int *px, int *py, void *m);
void *sub_0003E5B0(void *ctx, int x, int y, int *px, int *py, void *m);
void *sub_0003E610(void *ctx, int x, int y, int *px, int *py, int sel, int z, const char *fmt, ...);
void *sub_0003E6D0(void *ctx, int x, int y, int *px, int *py, int sel, A5bSVar *var);

/* 0x0005AC80: debug motion sequence menu for object (A, B): rows A, B, sequence,
   two spacers, Rescan and Save. Mode 0 resets, 1 edits (picking a sequence plays it),
   2 draws (with the current motion id), 4 applies the sequence, 5 runs the
   confirmed Rescan/Save. */
void *a5b_SeqMenu5AC80(void *ret, A5bSMenu *it, int mode)
{
    A5bSObj *o, *o2;
    A5bSSeq *r;
    int32_t *q;
    A5bSVar *vars;
    const char *msg;
    void *s;
    int x, y, j;

    if (mode == 0) {
        ret = sub_0003F780(ret, it, 0);
        a5b_objA3E4B50 = 0;
        a5b_objB3E4B4C = 0;
        sub_0003EC90(&it->set38->vars08[0], 0, 0, 0xFF, 1, 0x10);
        sub_0003EC90(&it->set38->vars08[1], a5b_objB3E4B4C, 0, 0xFF, 1, 0x10);
    }
    o = sub_0001D080(a5b_stageS42C8E4->objs1E8, a5b_objA3E4B50, a5b_objB3E4B4C);
    if (o && o->seqs30)
        r = (A5bSSeq *)sub_00083120(o->seqs30, o->seqs30->cur08);
    else
        r = 0;
    switch (mode) {
    case 0:
        if (o && r)
            sub_0003EC30(&it->set38->vars08[2], r->id04, 0, o->seqs30->n0C - 1, 1, 10);
        return ret;
    case 1:
        if (sub_0003F770(it))
            return ret;
        switch (it->cur04) {
        case 0:
            sub_0003F570(it);
            if (sub_0004ECE0(it->pad28) & 0x20) {
                a5b_objA3E4B50 = sub_0003EB10(&it->set38->vars08[it->cur04]);
                o2 = sub_0001D080(a5b_stageS42C8E4->objs1E8, a5b_objA3E4B50, a5b_objB3E4B4C);
                if (o2 && o2->seqs30 && (r = (A5bSSeq *)sub_00083120(o2->seqs30, o2->seqs30->cur08)) != 0) {
                    sub_0003EC30(&it->set38->vars08[2], r->id04, 0, o2->seqs30->n0C - 1, 1, 10);
                    sub_0007A9D0b(a5b_stageS42C8E4);
                    return ret;
                }
            }
            break;
        case 1:
            sub_0003F570(it);
            if (sub_0004ECE0(it->pad28) & 0x20) {
                a5b_objB3E4B4C = sub_0003EB10(&it->set38->vars08[it->cur04]);
                o2 = sub_0001D080(a5b_stageS42C8E4->objs1E8, a5b_objA3E4B50, a5b_objB3E4B4C);
                if (o2 && o2->seqs30 && (r = (A5bSSeq *)sub_00083120(o2->seqs30, o2->seqs30->cur08)) != 0) {
                    sub_0003EC30(&it->set38->vars08[2], r->id04, 0, o2->seqs30->n0C - 1, 1, 10);
                    sub_0007A9D0c(a5b_stageS42C8E4);
                    return ret;
                }
            }
            break;
        case 2:
            sub_0003F570(it);
            if ((sub_0004ECE0(it->pad28) & 0x20) && o) {
                q = sub_00083140(o->seqs30, sub_0003EB10(&it->set38->vars08[it->cur04]));
                if (q) {
                    sub_0005AB70(o, *q);
                    sub_0005AA20(o);
                    sub_0005AB00(o);
                    sub_0007A9D0d(a5b_stageS42C8E4);
                    return ret;
                }
            }
            break;
        case 5:
            if ((sub_0004ECE0(it->pad28) & 0x20) && o) {
                msg = a5b_strRescan26CA24;
                goto ask;
            }
            break;
        case 6:
            if ((sub_0004ECE0(it->pad28) & 0x20) && o) {
                msg = a5b_strSave26CA14;
            ask:
                sub_0003FA20(it->page30, 1, msg);
            }
            break;
        }
        sub_0007A9D0(a5b_stageS42C8E4);
        return ret;
    case 2:
        x = it->x18;
        y = it->y1C;
        s = sub_0003E460(ret, x, y, &x, &y, it);
        s = sub_0003E550(s, x, y, &x, &y, it);
        if (it->set38 && (vars = it->set38->vars08) != 0) {
            for (j = it->top0C; j < it->count08; j++) {
                if (j >= it->top0C + it->shown10)
                    break;
                if (j != 2)
                    s = sub_0003E6D0(s, x, y, &x, &y, j == it->cur04, &vars[j]);
                else {
                    if (o) {
                        q = sub_00083140(o->seqs30, sub_0003EB10(&it->set38->vars08[2]));
                        if (q) {
                            s = sub_0003E610(s, x, y, &x, &y, it->cur04 == 2, 0, a5b_fmtHex26CA08, vars[2].name00, *q);
                            continue;
                        }
                    }
                    s = sub_0003E610(s, x, y, &x, &y, it->cur04 == 2, 0, a5b_fmtNone26CA00, vars[2].name00);
                }
            }
        }
        ret = sub_0003E5B0(s, x, y, &x, &y, it);
        if (o && o->seqs30)
            return sub_0002E8C0(ret, 0x10, 0x1A0, 0x40404080, 0, 0, a5b_fmtMotion26C9F0, o->seqs30->cur08);
        return ret;
    case 4:
        a5b_sel3E4B38 = o;
        if (!o || !o->seqs30)
            return ret;
        if (o->seqs30->cur08 == sub_0003EB10(&it->set38->vars08[2]))
            return ret;
        q = sub_00083140(o->seqs30, sub_0003EB10(&it->set38->vars08[2]));
        if (!q)
            return ret;
        sub_0005AB70(o, *q);
        sub_0005AA20(o);
        sub_0005AB00(o);
        return ret;
    case 5:
        switch (it->cur04) {
        case 5:
            if (!it->busy14) {
                a5b_sel3E4B38 = o;
                a5b_seqFn3E4B54(0, &a5b_sel3E4B38);
            }
            break;
        case 6:
            if (!it->busy14) {
                a5b_sel3E4B38 = o;
                a5b_seqFnB3E4B54(1, &a5b_sel3E4B38);
            }
            break;
        }
        return ret;
    default:
        ret = sub_0003F780(ret, it, mode);
        return ret;
    }
}
