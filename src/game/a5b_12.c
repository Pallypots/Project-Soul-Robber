/* Area a5b, file 12: debug motion speed menu (0x0005B2C0). Names inferred. */
#include "a5b.h"

/* Per-file views. */
typedef struct A5bMVar { const char *name00; void *v04; uint8_t unk08[0x24 - 8]; } A5bMVar;
typedef struct A5bMVarSet { uint8_t unk00[8]; A5bMVar *vars08; } A5bMVarSet;
typedef struct A5bMPos { uint8_t unk00[0x20]; int32_t x20, y24; } A5bMPos;
typedef struct A5bMMenu {
    int32_t open00;
    int32_t cur04;
    int32_t count08;
    int32_t top0C;
    int32_t shown10;
    int32_t busy14;
    int32_t x18, y1C;
    int32_t cx20, cy24;
    int32_t pad28;
    void   *link2C;
    void   *page30;
    A5bMPos *pos34;
    A5bMVarSet *set38;
} A5bMMenu;
typedef struct A5bMAnim { uint8_t unk00[0xDC]; float lenDC; } A5bMAnim;
typedef struct A5bMSeqs { uint8_t unk00[8]; int32_t cur08; int32_t n0C; uint8_t unk10[4]; A5bMAnim *anim14; } A5bMSeqs;
typedef struct A5bMObj { uint8_t unk00[0x30]; A5bMSeqs *seqs30; } A5bMObj;

extern void       *a5b_stageS42C8E4;
extern A5bMObj    *a5b_sel3E4B38;
extern A5bSlotList *a5b_keys3E4B3C;        /* key list of the selected motion */
extern int32_t     a5b_key3E4B40;          /* key index argument */
extern float       a5b_time3E4B44;         /* time argument */
extern void       *a5b_res3E4B48;          /* callback result */
extern float       a5b_time3E4B5C;         /* current time */
extern void (*a5b_seqFn3E4B54)(int op, A5bMObj **o);
extern const uint8_t a5b_menu2DD4CC[];     /* sub-menu */
extern const char a5b_strSave26CA40[];     /* "Save ?" */
extern const char a5b_fmtKey26CA30[];      /* "%-8s %d [%s]" */
extern const char a5b_fmtMotion26C9F0[];   /* "motion: 0x%02x" */

int   a5b_SlotCountUsed(A5bSlotList *l);
void  sub_0003E410b(void *m, int a);       /* same function, separate call site */
int   r1e_UsedIndexOf(A5bSlotList *l, int target);
void  sub_0005AA20(void *o);
void  sub_0005AB00(void *o);
void  sub_0005ABD0(void *o, float t);
void  sub_0007A9D0(void *stage);
void  sub_0003E410(void *m, int a);
void  sub_0003F9E0(void *page, const void *menu);
void  sub_0003FA20(void *page, int a, const char *msg);
void  sub_0003EAB0(void *var, float v);
float sub_0003EB60(void *var);
int   sub_0003EB10(void *var);
void  sub_0003EC30(void *var, int v, int lo, int hi, int step, int big);
void  sub_0003ECD0(void *var, float v, float lo, float hi, float step, float big);
void *sub_0003E460(void *ctx, int x, int y, int *px, int *py, void *m);
void *sub_0003E550(void *ctx, int x, int y, int *px, int *py, void *m);
void *sub_0003E5B0(void *ctx, int x, int y, int *px, int *py, void *m);
void *sub_0003E610(void *ctx, int x, int y, int *px, int *py, int sel, int z, const char *fmt, ...);
void *sub_0003E6D0(void *ctx, int x, int y, int *px, int *py, int sel, A5bMVar *var);

/* 0x0005B2C0: debug motion key menu for the selected object: row 1 picks a
   key of the motion (shown with its name), row 3 the time. Mode 0 resets,
   1 edits (row 1 jumps to the key's time, rows 2/5 add or move keys, row 7
   asks to save), 2 draws, 3 links the selection, 4 runs the confirmed
   action, 5 refreshes the object. */
void *a5b_KeyMenu5B2C0(void *ret, A5bMMenu *it, int mode)
{
    A5bMObj *sel = a5b_sel3E4B38;
    A5bSlotList *lst, *l2;
    A5bMVar *vars, *v;
    void *s;
    int x, y, j, k, f;
    float t;

    if (!sel || !sel->seqs30 || sel->seqs30->n0C <= 0) {
        if (mode == 0)
            sub_0003E410(it, -1);
        return ret;
    }
    a5b_seqFn3E4B54(3, &a5b_sel3E4B38);
    lst = a5b_keys3E4B3C;
    if (!lst) {
        if (mode == 0)
            sub_0003E410b(it, -1);
        return ret;
    }
    switch (mode) {
    case 0:
        ret = sub_0003F780(ret, it, 0);
        sub_0003EC30(&it->set38->vars08[1], 0, 0, a5b_SlotCountUsed(lst) - 1, 1, 10);
        if (a5b_SlotCountUsed(lst) > 0)
            it->set38->vars08[1].v04 = a5b_g3E4B58;
        else
            it->set38->vars08[1].v04 = 0;
        sub_0003ECD0(&it->set38->vars08[3], 0.0f, 0.0f, sel->seqs30->anim14->lenDC, 0.5f, 10.0f);
        a5b_time3E4B5C = 0.0f;
        sub_0005AA20(sel);
        sub_0005ABD0(sel, a5b_time3E4B5C);
        sub_0007A9D0(a5b_stageS42C8E4);
        return ret;
    case 1:
        if (sub_0003F770(it))
            return ret;
        switch (it->cur04) {
        case 1:
            if (a5b_SlotCountUsed(lst) <= 0)
                break;
            if (sub_0003F570(it)) {
                k = r1e_UsedIndexOf(lst, sub_0003EB10(&it->set38->vars08[1]));
                if (k >= 0) {
                    a5b_time3E4B5C = lst->slots[k].f04;
                    sub_0003EAB0(&it->set38->vars08[3], a5b_time3E4B5C);
                    sub_0005ABD0(sel, a5b_time3E4B5C);
                    sub_0007A9D0(a5b_stageS42C8E4);
                }
            }
            if (sub_0004ECE0(it->pad28) & 0x10) {
                sub_0003F9E0(it->page30, a5b_menu2DD4CC);
            } else if ((int8_t)sub_0004ECE0(it->pad28) < 0) {
                a5b_key3E4B40 = sub_0003EB10(&it->set38->vars08[1]);
                a5b_seqFn3E4B54(8, &a5b_sel3E4B38);
            }
            break;
        case 2:
            if (sub_0004ECE0(it->pad28) & 0x20) {
                a5b_time3E4B44 = a5b_time3E4B5C = sub_0003EB60(&it->set38->vars08[3]);
                a5b_seqFn3E4B54(4, &a5b_sel3E4B38);
                sub_0003EC30(&it->set38->vars08[1], a5b_key3E4B40, 0, a5b_SlotCountUsed(lst) - 1, 1, 10);
            }
            break;
        case 3:
            if (sub_0003F570(it)) {
                a5b_time3E4B5C = sub_0003EB60(&it->set38->vars08[3]);
                sub_0005ABD0(sel, a5b_time3E4B5C);
                sub_0007A9D0(a5b_stageS42C8E4);
            }
            break;
        case 5:
            if (sub_0004ECE0(it->pad28) & 0x20) {
                a5b_key3E4B40 = sub_0003EB10(&it->set38->vars08[1]);
                a5b_seqFn3E4B54(5, &a5b_sel3E4B38);
                sub_0003EC30(&it->set38->vars08[1], a5b_key3E4B40, 0, a5b_SlotCountUsed(lst) - 1, 1, 10);
            }
            break;
        case 7:
            if (sub_0004ECE0(it->pad28) & 0x20)
                sub_0003FA20(it->page30, 1, a5b_strSave26CA40);
            break;
        }
        if (a5b_SlotCountUsed(lst) > 0)
            it->set38->vars08[1].v04 = a5b_g3E4B58;
        else
            it->set38->vars08[1].v04 = 0;
        return ret;
    case 2:
        if (it->cur04 == 1 && a5b_SlotCountUsed(lst) > 0) {
            a5b_key3E4B40 = sub_0003EB10(&it->set38->vars08[1]);
            a5b_res3E4B48 = ret;
            a5b_seqFn3E4B54(9, &a5b_sel3E4B38);
            ret = a5b_res3E4B48;
        }
        if (it->open00 & (it->pos34 != 0)) {
            x = it->pos34->x20;
            y = it->pos34->y24;
        } else {
            x = it->x18;
            y = it->y1C;
        }
        s = sub_0003E460(ret, x, y, &x, &y, it);
        s = sub_0003E550(s, x, y, &x, &y, it);
        if (it->set38 && (vars = it->set38->vars08) != 0) {
            for (j = it->top0C; j < it->count08; j++) {
                if (j >= it->top0C + it->shown10)
                    break;
                if (j != 1) {
                    f = j == it->cur04;
                    v = &vars[j];
                } else {
                    a5b_res3E4B48 = 0;
                    l2 = a5b_keys3E4B3C;
                    if (l2 && l2->count > 0) {
                        a5b_seqFn3E4B54(10, &a5b_sel3E4B38);
                        if (a5b_res3E4B48) {
                            s = sub_0003E610(s, x, y, &x, &y, it->cur04 == 1, 1, a5b_fmtKey26CA30,
                                             it->set38->vars08[1].name00,
                                             sub_0003EB10(&it->set38->vars08[1]), a5b_res3E4B48);
                            goto cursor;
                        }
                    }
                    f = it->cur04 == 1;
                    v = &vars[1];
                }
                s = sub_0003E6D0(s, x, y, &x, &y, f, v);
            cursor:
                if (j == it->cur04) {
                    it->cx20 = x + 0x20;
                    it->cy24 = y;
                }
            }
        }
        ret = sub_0003E5B0(s, x, y, &x, &y, it);
        if (sel->seqs30)
            return sub_0002E8C0(ret, 0x10, 0x1A0, 0x40404080, 0, 0, a5b_fmtMotion26C9F0, sel->seqs30->cur08);
        return ret;
    case 3:
        it->link2C = &a5b_sel3E4B38;
        return ret;
    case 4:
        switch (it->cur04) {
        case 7:
            if (!it->busy14)
                a5b_seqFn3E4B54(2, &a5b_sel3E4B38);
            return ret;
        case 1:
            switch (it->busy14) {
            case 0:
                a5b_key3E4B40 = sub_0003EB10(&it->set38->vars08[1]);
                a5b_seqFn3E4B54(6, &a5b_sel3E4B38);
                sub_0003EC30(&it->set38->vars08[1], a5b_key3E4B40, 0, a5b_SlotCountUsed(lst) - 1, 1, 10);
                return ret;
            case 1:
                a5b_key3E4B40 = sub_0003EB10(&it->set38->vars08[1]);
                a5b_seqFn3E4B54(5, &a5b_sel3E4B38);
                sub_0003EC30(&it->set38->vars08[1], a5b_key3E4B40, 0, a5b_SlotCountUsed(lst) - 1, 1, 10);
                return ret;
            }
        }
        return ret;
    case 5:
        sub_0005AB00(sel);
        return ret;
    default:
        return sub_0003F780(ret, it, mode);
    }
}
