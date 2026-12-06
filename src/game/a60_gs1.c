/* Area a60, /GS file 1: title screen start-up 0x0006CAB0. Names inferred. */
#include "a60.h"
#include "a60_title.h"

extern int32_t a60_res2DF0A0[10];         /* 0x002DF0A0 resource ids of the title files */
extern int32_t a60_v3E6618;               /* 0x003E6618 */
extern int32_t a60_flags429074;           /* 0x00429074 */
extern int32_t a60_v42AC74;               /* 0x0042AC74 */
extern int32_t a60_v428F20;               /* 0x00428F20 */
extern int32_t a60_v429704, a60_v429708;  /* 0x00429704 / 0x00429708 */
extern uint8_t a60_tbl42970C[12];         /* 0x0042970C */
extern uint8_t a60_tbl42972C[0x13];       /* 0x0042972C */
extern uint8_t a60_b42A024, a60_b42A025;
extern uint8_t a60_b42A82C, a60_b42A82D, a60_b42A82E, a60_b42A82F;
extern A60TitleState a60_title428F80;     /* 0x00428F80 */
extern uint8_t   a60_anim428F40[];        /* 0x00428F40 */
extern A60Sprite a60_spr42C27C[5];        /* 0x0042C27C */
extern A60Sprite a60_spr428FB4;           /* 0x00428FB4 */
extern A60Sprite a60_spr42A02C[3];        /* 0x0042A02C */
extern A60Sprite a60_spr42A200[3];        /* 0x0042A200 */
extern A60Pair   a60_posA42C588[5];       /* 0x0042C588 */
extern A60Pair   a60_posB42C5B0[5];       /* 0x0042C5B0 */
extern A60Layout a60_layouts42C600[3];    /* 0x0042C600 */

int   sub_00038070(int a);
void  sub_0004F700(int a);
void  sub_0004F720(void);
void *sub_00053D70(int id);
void  sub_00014DA0(void *bank);
void  sub_0006CA50(int a, int b);
void  sub_00065350(void);
void  sub_0006A320(void);
void  sub_00062160(void);
void  sub_00072FB0(void);
void  sub_0006DB00(void);
void  sub_0002B820(void);
void  sub_00075F00(void *anim);
int   sub_00052A10(void);
int   sub_0007E070(char *buf, int size, const char *fmt, ...);
int   sub_00053D50(const char *path, int a);
void  sub_00068E20(void);
void  sub_00065AA0(void);
void  sub_00065EE0(int a, int b);
void  sub_0006AEF0(int a);
void  sub_000646E0(void);
void  sub_00023D80(int a, int b);
void  sub_00024D30(int a, int b);
void  sub_00074160(void);
void  sub_0006DD40(void);
void  sub_00072EB0(void *anim, int a);
void  sub_00072EE0(void *anim, int a, float t, int b);

#define A60_PAGE  ((volatile uint8_t *)a60_title428F80.page)   /* separate byte stores */
#define A60_ALPHA ((volatile uint8_t *)a60_title428F80.alpha)
#define A60_WORK ((A60TitleWork *)a60_work42C5E8)

static __forceinline void a60_ApplyLayout(const A60Layout *l)
{
    a60_posA42C588[0] = l->e[0].p;
    a60_posB42C5B0[0] = l->e[0].q;
    a60_posA42C588[1] = l->e[1].p;
    a60_posB42C5B0[1] = l->e[1].q;
    a60_posA42C588[2] = l->e[2].p;
    a60_posB42C5B0[2] = l->e[2].q;
    a60_posA42C588[3] = l->e[3].p;
    a60_posB42C5B0[3] = l->e[3].q;
    a60_posA42C588[4] = l->e[4].p;
    a60_posB42C5B0[4] = l->e[4].q;
}

/* 0x0006CAB0: start the title screen: load the title textures and sprites, set up the
   sub screens and the two save-name texts, then enter the page the title command asks
   for (0 top, 1 options or a stage-select entry, 2 map, 3 and 4 the two record pages
   with their layouts, 5 the gallery), and start the fade. Returns 0. */
int a60_TitleStart(void)
{
    char buf[0x80];
    void *bank, *b2;
    int i, v;
    uint32_t pg;
    volatile int vv;

    a60_v3E6618 = sub_00038070(2);
    sub_0004F700(0xA0);
    a60_v428F74 = sub_00084C00(sub_00053D70(a60_res2DF0A0[0]), 0);
    a60_v42C5EC = sub_00084C00(sub_00053D70(a60_res2DF0A0[1]), 0);
    bank = sub_00053D70(a60_res2DF0A0[2]);
    sub_00014DA0(bank);
    sub_00014D00(&a60_spr42C27C[0], bank, a60_v428F74);
    a60_spr42C27C[0].tex44 = a60_v42C5EC;
    for (i = 0; i < 5; i++) {
        a60_spr42C27C[i] = a60_spr42C27C[0];
        sub_00014E30(&a60_spr42C27C[i], i, 0, 0, 0);
    }
    a60_h42C6F0 = -1;
    a60_v3E68A8 = sub_00084C00(sub_00053D70(a60_res2DF0A0[3]), 0);
    bank = sub_00053D70(a60_res2DF0A0[5]);
    sub_00014DA0(bank);
    sub_00014D00(&a60_spr428FB4, bank, a60_v3E68A8);
    sub_00014E30(&a60_spr428FB4, 0, 0, 0, 0);
    sub_0006CA50(0, 0);
    b2 = sub_00053D70(a60_res2DF0A0[4]);
    bank = sub_00053D70(a60_res2DF0A0[6]);
    a60_v3E6614 = sub_00084C00(b2, 0);
    sub_00014DA0(bank);
    sub_00014D00(&a60_spr42A02C[0], bank, a60_v3E68A8);
    a60_spr42A02C[0].tex44 = a60_v3E6614;
    sub_00014E30(&a60_spr42A02C[0], 0, 0, 0, 0);
    a60_spr42A02C[1] = a60_spr42A02C[0];
    a60_spr42A02C[2] = a60_spr42A02C[0];
    bank = sub_00053D70(a60_res2DF0A0[7]);
    sub_00014DA0(bank);
    sub_00014D00(&a60_spr42A200[0], bank, a60_v3E68A8);
    a60_spr42A200[0].tex44 = a60_v3E6614;
    sub_00014E30(&a60_spr42A200[0], 0, 0, 0, 0);
    a60_spr42A200[1] = a60_spr42A200[0];
    a60_spr42A200[2] = a60_spr42A200[0];
    sub_00065350();
    sub_0006A320();
    sub_00062160();
    sub_00072FB0();
    sub_0006DB00();
    sub_0002B820();
    sub_00075F00(A60_WORK->anim);
    sub_0003FAB0(A60_WORK->owner, A60_WORK->anim);
    sub_0004F700(0xA0);
    sub_0007E070(buf, 0x7F, (const char *)a60_res2DF0A0[8], sub_00052A10(), sub_00052A10());
    A60_WORK->h9208 = sub_00053D50(buf, 0);
    sub_0007E070(buf, 0x7F, (const char *)a60_res2DF0A0[9], sub_00052A10(), sub_00052A10());
    A60_WORK->h920C = sub_00053D50(buf, 0);
    sub_00018620(A60_WORK->owner, 6);
    a60_flags429074 |= 4;
    switch (a60_cmd3E6610) {
    case 0:
        A60_PAGE[0] = 0;
        A60_PAGE[1] = 0;
        A60_PAGE[2] = 0;
        A60_PAGE[3] = 0;
        A60_ALPHA[0] = 0x80;
        break;
    case 1:
        vv = a60_arg3E661C;   /* volatile: keeps the original signed range tests */
        if (vv >= 0x38 && vv <= 0x3F && vv != 0x3D) {
            sub_00068E20();
            v = a60_arg3E661C;
            A60_ALPHA[0] = 0x80;
            A60_ALPHA[2] = 0x80;
            A60_PAGE[0] = 0;
            A60_PAGE[1] = 3;
            A60_PAGE[2] = 0;
            A60_PAGE[3] = 0;
            a60_title428F80.b28 = 4;
            a60_v429708 = 1;
            a60_v429704 = 0;
            for (i = 0; i < 0x13; i++) {
                if (a60_tbl42972C[i] == v) {
                    a60_title428F80.item10 = i;
                    break;
                }
            }
            a60_title428F80.cursor0C = 0xF;
            break;
        }
        sub_00065AA0();
        A60_PAGE[0] = 0;
        A60_PAGE[1] = 1;
        A60_PAGE[2] = 2;
        A60_PAGE[3] = 0;
        A60_ALPHA[0] = 0x80;
        a60_title428F80.b28 = 0;
        sub_00065EE0(1, a60_arg3E661C);
        v = a60_arg3E661C;
        if (v == 0x1D) {
            a60_title428F80.cursor0C = 0xE;
            break;
        }
        if (v == 0x1E)
            a60_title428F80.swap30 = 0x27;
        else if (v == 0x27)
            a60_title428F80.swap30 = 0x1E;
        else if (v == 0x20)
            a60_title428F80.swap30 = 0x29;
        else if (v == 0x29)
            a60_title428F80.swap30 = 0x20;
        for (i = 0; i < 0xC; i++) {
            if (a60_tbl42970C[i] == v) {
                a60_title428F80.cursor0C = i;
                break;
            }
        }
        break;
    case 2:
        A60_PAGE[0] = 1;
        A60_PAGE[1] = 0;
        A60_PAGE[2] = 0;
        A60_PAGE[3] = 0;
        sub_0006AEF0(1);
        a60_title428F80.mode08 = 1;
        break;
    case 3:
        v = a60_arg3E661C;
        if (v >= 0xD)
            pg = 3;
        else
            pg = (v >= 9) + 1;
        A60_PAGE[1] = 0;
        sub_000646E0();
        A60_PAGE[1] = (uint8_t)pg;
        sub_000646E0();
        A60_PAGE[0] = 2;
        A60_PAGE[1] = (uint8_t)pg;
        A60_PAGE[2] = 0;
        A60_PAGE[3] = 0;
        a60_b42A025 = 0x80;
        a60_b42A024 = 0x80;
        A60_ALPHA[0] = 0;
        A60_ALPHA[1] = 0;
        sub_00023D80(5, 0);
        sub_00024D30(6, 0);
        a60_ApplyLayout(&a60_layouts42C600[1]);
        a60_title428F80.mode08 = 2;
        break;
    case 4:
        A60_PAGE[1] = 0;
        sub_00074160();
        if (a60_arg3E661C < 7) {
            A60_PAGE[1] = 2;
            sub_00074160();
            A60_PAGE[1] = 2;
        } else {
            A60_PAGE[1] = 1;
            sub_00074160();
            A60_PAGE[1] = 1;
        }
        a60_b42A82D = 0x80;
        A60_PAGE[0] = 3;
        A60_PAGE[2] = 0;
        A60_PAGE[3] = 0;
        a60_b42A82F = 0x80;
        a60_b42A82E = 0x80;
        a60_b42A82C = 0x80;
        A60_ALPHA[0] = 0;
        A60_ALPHA[1] = 0;
        sub_00023D80(5, 0);
        sub_00024D30(6, 0);
        a60_ApplyLayout(&a60_layouts42C600[2]);
        a60_title428F80.mode08 = 3;
        break;
    case 5:
        A60_PAGE[0] = 4;
        A60_PAGE[1] = 0;
        A60_PAGE[2] = 0;
        A60_PAGE[3] = 0;
        sub_0006DD40();
        v = a60_arg3E661C;
        a60_title428F80.mode08 = 4;
        if (v != 0) {
            A60_PAGE[0] = 4;
            A60_PAGE[1] = (uint8_t)v;
            sub_0006DD40();
            a60_v42AC74 = a60_arg3E661C - 1;
            sub_00048A00(3, 0x3E8);
        }
        break;
    }
    sub_00072EB0(a60_anim428F40, 0);
    sub_00072EE0(a60_anim428F40, 0, 8.0f, 0);
    a60_v428F20 = 0;
    sub_0004F720();
    return 0;
}
