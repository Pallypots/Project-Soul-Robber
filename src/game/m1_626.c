/* Area m1, file 626: enemy hit reaction by kind (0x0013DF90). Names inferred. */
#include <stdint.h>

typedef struct M1Obj626 { uint8_t unk00[4]; int32_t type4; int32_t live8; } M1Obj626;
typedef struct M1Ai626 {
    uint8_t unk00[0x22];
    uint8_t b22;              /* bit 0: can be knocked back */
    uint8_t unk23[0x50 - 0x23];
    int32_t st50;             /* +0x50 AI state */
    uint8_t unk54[4];
    int32_t sub58;            /* +0x58 */
} M1Ai626;
typedef struct M1Spin626 { uint8_t unk00[0x10]; float rate10, f14, f18, ang1C; } M1Spin626;
extern float m1_frameUnits42C858;     /* 0x0042C858 */
M1Ai626   *sub_0001D960(M1Obj626 *o, int32_t slot);
void       m1_AiReset1134B0(M1Ai626 *a);
void       m1_AiGoto113040(M1Obj626 *o, M1Ai626 *a, int32_t st);
M1Spin626 *sub_001133E0(M1Ai626 *a, int32_t k);

/* 0x0013DF90: react to hit kind k on live enemy o (type 2). Kinds 0, 1, 3
   need the AI in states 12-16 or 41-45. Kind 0 knocks it back (state 0x14,
   then spins its part 3 at 3 degrees per frame from 150 degrees) if it can
   be knocked back, else state 0x28; kinds 1 and 3 send it to state 0x11;
   kinds 2 and 4 set the sub-state of state 0x11 to 2 or 3. */
void m1_EnemyHitKind13DF90(M1Obj626 *o, int k)
{
    M1Ai626 *a;
    M1Spin626 *s;
    int n;
    volatile int nv;          /* stops cl duplicating the shared call per path */

    if (o == 0)
        return;
    if (o->type4 != 2 || o->live8 != 1)
        return;
    a = sub_0001D960(o, 4);
    if (a == 0)
        return;
    if (k != 2 && k != 4) {
        if (!((a->st50 >= 12 && a->st50 <= 16) || (a->st50 >= 0x29 && a->st50 <= 0x2D)))
            return;
    }
    switch (k) {
    case 0:
        if (!(a->b22 & 1)) {
            n = 0x28;
            goto go;
        }
        n = 0x14;
        goto reset;
    case 1:
    case 3:
        n = 0x11;
    reset:
        m1_AiReset1134B0(a);
    go:
        nv = n;
        m1_AiGoto113040(o, a, nv);
        if (nv == 0x14) {
            s = sub_001133E0(a, 3);
            if (s != 0) {
                s->rate10 = m1_frameUnits42C858 * 0.05235988f;
                s->f14 = 0.0f;
                s->f18 = 0.0f;
                s->ang1C = 2.617994f;
            }
        }
        return;
    case 2:
        if (a->st50 == 0x11)
            a->sub58 = 2;
        return;
    case 4:
        if (a->st50 == 0x11)
            a->sub58 = 3;
        return;
    }
}
