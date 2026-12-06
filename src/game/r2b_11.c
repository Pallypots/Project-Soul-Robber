/* Area r2b, group 11: shop/stage cutscene step 0x000D75E0. Names inferred. */
#include "r2b.h"

extern float a50_framesPerSecond;      /* 0x0042C964 */
extern uint8_t ae0_obj3E1270[];        /* 0x003E1270 */

typedef struct R2bCutObj { uint8_t unk00[0x14]; void *anim14; } R2bCutObj;
typedef struct R2bCutNode { uint8_t unk00[0x30]; R2bCutObj *obj30; } R2bCutNode;

int   sub_0004ECE0(int pad);
void  sub_000DFE60(void);
int   sub_000D9000(int a);
void  sub_000CF3C0(void *p, int a);
void  sub_000D1D00(void *p);
void  sub_0019BE90(int a);
void  sub_000DE590(void);
int   sub_00037FD0(int a);
int   sub_000DE610(void);
void  sub_00022750(int a);
R2bCutNode *sub_000DE170b(int a, int b);
void  sub_000CF330(void *p, void *pos, float t);
void  sub_00174410(void *o);
int   sub_001729D0(void);
int   sub_00022770(void);
int   sub_00037FE0(void);
void  sub_00019000(void *o, int a);
void  sub_0001AB00(void *o, int a, int b, int c, int d);
void  sub_000CF490(void *p, int a);
void  sub_00174470(int a);
void  sub_000D72B0(void);
int   sub_000D71F0(void);
void  sub_00048330(int a, int b);
int   sub_00048B20(int a, int b);
void  sub_000CEEA0(void);
void  sub_000CEDA0(int a);
void  sub_000CEDF0(int a);
void  sub_000CEF00(void);
int   sub_001AEE50(void *obj, int b);
void  sub_001744C0(void);
void  sub_000DE680(void);
void  sub_000CF4E0(void *p);
void  sub_000CF3F0(void *p, int a, int b);
void  sub_0019BEB0(int a);

#define M     r2_modes3EDB60
#define STAGE (&r2b_stages2E7D58[M.unk08])
#define ENT   (&r2b_stages2E7D58[M.unk08].ent14[M.i0C])

/* 0x000D75E0: run one step of the stage cutscene script (step in 0x003EDB64). */
void r2b_CutsceneStepD75E0(void)
{
    if (M.f14 > 0.0f)
        M.f14 -= 1.0f / a50_framesPerSecond;
    {
        volatile int st = M.i04;
        if (st >= 9 && st <= 0xB) {
            if (sub_0004ECE0(0) & 0x800) {
                sub_000DFE60();
                M.i04 = 0xC;
            }
        }
    }
    switch (M.i04) {
    case 1:
        M.unk18[3] = STAGE->i0C;
        M.unk18[4] = STAGE->i10;
        M.i04 = 2;
        return;
    case 2: {
        int i;
        for (i = 0; i < 4; i++) {
            if (sub_000D9000(0) == M.unk18[4] + i) {
                M.unk10 = i;
                M.i04 = 3;
                return;
            }
        }
        M.i04 = 0;
        M.i00 = 2;
        return;
    }
    case 3:
        sub_000CF3C0(&g_stats, 2);
        sub_000D1D00(&g_stats);
        sub_0019BE90(0x103);
        sub_000DE590();
        M.i9C = sub_00037FD0(3);
        M.i04 = 5;
        return;
    case 5:
        if (sub_000DE610())
            return;
        sub_00022750(2);
        M.i04 = 4;
        return;
    case 4: {
        R2bCutNode *o = sub_000DE170b(6, STAGE->id08);
        if (o == 0)
            return;
        sub_000CF330(&g_stats, (uint8_t *)o + 0x60, 8.0f);
        sub_00174410(o);
        M.i40 = (int32_t)o;
        M.i04 = 6;
        return;
    }
    case 6:
        if (sub_001729D0() && sub_00022770() == 3 && sub_00037FE0())
            M.i04 = 7;
        return;
    case 7:
        sub_00019000(ae0_obj3E1270, 3);
        sub_0001AB00(ae0_obj3E1270, 3, 1, M.unk10 + M.unk18[3], 1);
        M.i04 = 8;
        return;
    case 8: {
        int s;
        if (M.i2C[1] != ENT->i04) {
            sub_000CF490(&g_stats, ENT->i04);
            M.i2C[1] = ENT->i04;
        }
        if (M.i2C[2] != ENT->i08) {
            sub_00174470(ENT->i08);
            M.i2C[2] = ENT->i08;
        }
        if (M.i0C == 0 && (STAGE->flags00 & 0x200))
            sub_000D72B0();
        s = sub_000D71F0();
        if (s != -1) {
            if (M.i2C[3] != -1) {
                if (s == M.i2C[4])
                    goto same;
                sub_00048330(M.i2C[3], 0);
                M.i2C[3] = -1;
            }
            if (s != M.i2C[4]) {
                M.i2C[4] = s;
                M.i2C[3] = sub_00048B20(s, 0);
            }
        }
    same:
        M.f14 = ENT->f14;
        if (M.i2C[0] != ENT->i00) {
            M.i2C[0] = ENT->i00;
            if (ENT->i00 == 0) {
                sub_000CEEA0();
                sub_000CEDA0(M.i40);
            } else {
                sub_000CEDF0(M.i40);
                sub_000CEF00();
            }
        }
        switch (ENT->kind0C) {
        case 0: M.i04 = 9; return;
        case 2: M.i04 = 0xB; return;
        case 3: M.i04 = 0xE; return;
        case 5: M.i04 = 0x10; return;
        case 6: M.i04 = 0x11; return;
        }
        return;
    }
    case 14: {
        R2bCutNode *o = sub_000DE170b(6, STAGE->id08);
        if (!(sub_001AEE50(o->obj30->anim14, 0) & 2) && af0_GetVar3EE6AC() != 2)
            return;
        sub_00174470(0);
        M.i2C[2] = 0;
        M.i04 = 9;
        return;
    }
    case 16: {
        R2bCutNode *o = sub_000DE170b(6, STAGE->id08);
        if (!(sub_001AEE50(o->obj30->anim14, 0) & 2))
            return;
        sub_00174470(0);
        M.i2C[2] = 0;
        M.i04 = 0xB;
        return;
    }
    case 9:
        if (af0_GetVar3EE6AC() == 3)
            M.i04 = 0xA;
        return;
    case 10:
        if (af0_GetVar3EE6AC() == 1) {
            M.i0C++;
            M.i04 = 8;
        }
        return;
    case 11:
        if (af0_GetVar3EE6AC() == 5)
            M.i04 = 0xC;
        return;
    case 12:
        if (M.i2C[3] != -1)
            sub_00048330(M.i2C[3], 0);
        M.i2C[3] = -1;
        M.i2C[4] = -1;
        sub_000CEF00();
        sub_000CEDA0(M.i40);
        sub_00019000(ae0_obj3E1270, 1);
        sub_000CF490(&g_stats, 0);
        sub_001744C0();
        sub_00022750(1);
        sub_00037FD0(M.i9C);
        M.i04 = 0xD;
        return;
    case 13:
        if (sub_00022770() == 3 && sub_00037FE0()) {
            sub_000DE680();
            sub_000CF4E0(&g_stats);
            sub_000CF3F0(&g_stats, 2, 0);
            sub_0019BEB0(0x103);
            M.i00 = 2;
            M.i04 = 0;
        }
        return;
    }
}
