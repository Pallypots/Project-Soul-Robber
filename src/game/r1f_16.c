/* Area r1f, group 16: chapter-select menu steps 0x00043A90 and 0x00043C20.
   Names inferred. */
#include "r1f.h"

extern int32_t a30_g3DF9BC, a30_g3DF9B8, a30_g3DF1D8, a30_g3DF1D4;
extern int32_t a30_g41316C, a30_g413170;
extern int32_t r1f_g3DF1E8;         /* 0x003DF1E8 next menu step */
extern int32_t m1_mnMode3DF1EC;     /* 0x003DF1EC */
extern int32_t r1k_g3DF1F0;         /* 0x003DF1F0 */
extern int32_t r1k_g3DF1F4;         /* 0x003DF1F4 */
extern int32_t m1_mnPick3DF1FC;     /* 0x003DF1FC picked entry */
extern int32_t r1f_g3DF9B0;         /* 0x003DF9B0 */
extern int32_t m1_label41318C;      /* 0x0041318C */
extern uint8_t a4c_obj428F40[];     /* 0x00428F40 */

void sub_00023C00(void);
void a5b_Set3E3944(int v);
void a5b_Set3E393C(int v);
void m1_RoomEnter040950(int room);
void sub_000409E0(int room);
void sub_00048860(int a, int b, int c);
int  r1_KeyQueryW(int a, int b, int c);
void sub_000488C0(int a, int b, int c);
int  sub_00047A50(int a, int b, int c);
int  sub_00038070(int a);
void sub_00026280(int a, int b);
int  sub_000D9A70(int id);
void sub_000DDEF0(int a, int b);
void sub_000D9AB0(int bit);
void sub_001A0D30(int a, int b);
void sub_00072EE0(void *o, int a, float t, int b);
void sub_000487F0(int a, int b, int c);
int  r1_KeyStateW(int a, int b, int c);

/* 0x00043A90: one step of the chapter-select menu, then the common menu
   update 0x00023C00. */
void r1f_ChapterMenuStep43A90(void)
{
    switch (a30_g3DF9B8) {
    case 1:
        if (a30_g3DF9BC > 0x18)
            goto done;
        switch (m1_mnMode3DF1EC) {
        case 0:
            switch (m1_mnPick3DF1FC) {
            case 0:
                goto done;
            case 1: {
                int v = Stats_Get(&g_stats, 0);
                Stats_Set(&g_stats, 1, v);
                sub_00026280(v, v);
                r1f_g3DF1E8 = 5;
                break;
            }
            case 2:
                a30_g3DF1D8 = 1;
                r1f_g3DF1E8 = 5;
                break;
            case 3:
                m1_label41318C = 0;
                a30_g3DF1D8 = 0;
                a30_g41316C = 0;
                if (sub_000D9A70(0xF1))
                    a30_g413170 = 3;
                else
                    a30_g413170 = sub_000D9A70(0xF2) ? 4 : 5;
                sub_000DDEF0(-1, -1);
                sub_000D9AB0(0xF7);
                r1f_g3DF1E8 = 5;
                break;
            case 4:
                a5b_Set3E3944(0);
                a5b_Set3E393C(1);
                sub_001A0D30(7, 0);
                m1_mnMode3DF1EC++;
                break;
            }
            break;
        case 1:
            r1f_g3DF1E8 = 1;
            m1_mnMode3DF1EC = 2;
            r1k_g3DF1F0 = 0xF2;
            r1k_g3DF1F4 = 0;
            sub_00072EE0(a4c_obj428F40, 0, 8.0f, 0);
            sub_00048A00(0x26, 0);
            break;
        }
        break;
    case 0:
    case 2:
    done:
        r1f_g3DF1E8 = 5;
        break;
    }
    sub_00023C00();
}

/* 0x00043C20: leave the chapter-select menu: enter the picked chapter (2),
   wait for the key/sound streams (1) or reset the grade block (0). */
void r1f_ChapterMenuLeave43C20(void)
{
    switch (a30_g3DF9B8) {
    case 0:
        if (a30_g3DF9BC <= 0x18) {
            g_grade.time = 0.0f;
            g_grade.bestCombo = 0;
            g_grade.damage = 0;
            g_grade.exclaim = 0;
            ((volatile int8_t *)g_grade.rank)[0] = 0;
            ((volatile int8_t *)g_grade.rank)[1] = 0;
            ((volatile int8_t *)g_grade.rank)[2] = 0;
            ((volatile int8_t *)g_grade.rank)[3] = 0;
            g_grade.grade = 0;
            Clock_ResetChapter();
        }
        r1f_g3DF1E8 = 6;
        return;
    case 1:
        sub_000488C0(0x258, 0, 0);
        while (sub_00047A50(0x258, 0, 0))
            sub_000580D0();
        sub_000488C0(0x258, 0, 1);
        while (sub_00047A50(0x258, 0, 1))
            sub_000580D0();
        if (a30_g3DF9BC > 0x18) {
            sub_000487F0(a30_g41316C, a30_g413170, 0);
            while (r1_KeyStateW(a30_g41316C, a30_g413170, 0) != 2)
                sub_000580D0();
            sub_00048860(a30_g41316C, a30_g413170, 0);
            while (r1_KeyQueryW(a30_g41316C, a30_g413170, 0))
                sub_000580D0();
            sub_000487F0(a30_g41316C, a30_g413170, 1);
            while (r1_KeyStateW(a30_g41316C, a30_g413170, 1) != 2)
                sub_000580D0();
            sub_00048860(a30_g41316C, a30_g413170, 1);
            while (r1_KeyQueryW(a30_g41316C, a30_g413170, 1))
                sub_000580D0();
        }
        sub_00038070(r1f_g3DF9B0);
        r1f_g3DF1E8 = 6;
        return;
    case 2:
        if (a30_g3DF1D4 == 1) {
            int v = Stats_Get(&g_stats, 0);
            int n = m1_mnPick3DF1FC + 1;
            m1_RoomEnter040950(n);
            sub_000409E0(n);
            Grade_ApplyChapterUnlocks(n);
            Stats_Set(&g_stats, 1, v);
            sub_00026280(v, v);
        }
        sub_00038070(r1f_g3DF9B0);
        r1f_g3DF1E8 = 6;
        return;
    }
}
