/* Area m1, file 663: pick the next AI move by range and health (0x0010FD50). Names inferred. */
#include <stdint.h>
#include <xmmintrin.h>

typedef struct M1PkO663 {
    uint8_t unk00[8];
    int32_t kind08;         /* +0x08 */
    uint8_t unk0C[0x60 - 0x0C];
    float   pos60[4];       /* +0x60 */
} M1PkO663;
typedef struct M1PkS663 {
    uint8_t unk00[0x54];
    float   hp54;           /* +0x54 */
    float   hpMax58;        /* +0x58 */
    uint8_t unk5C[0x6C - 0x5C];
    int32_t state6C;        /* +0x6C */
    uint8_t unk70[0x14C - 0x70];
    int32_t band14C;        /* +0x14C distance band 0..3 */
    int32_t hurt150;        /* +0x150 0, 1 (below half), 2 (below quarter) */
    int32_t f154;           /* +0x154 */
    int32_t low158;         /* +0x158 Jack below half health */
} M1PkS663;
typedef struct M1PkPick663 { uint8_t weight; int8_t state; } M1PkPick663;
extern M1PkPick663 m1_aiPick319AE8[][6];   /* 0x00319AE8 weight/state pairs */
extern M1PkO663 *g_playerObj;
extern uint8_t   m1_stats41FEC0[];
M1PkS663 *sub_0001D960(M1PkO663 *o, int k);
int    sub_000CF790(void *stats, int max);
void   sub_000F3D10(M1PkO663 *o, M1PkS663 *s, int st);
void   sub_000F3D10b(M1PkO663 *o, M1PkS663 *s, int st);   /* alias: keeps this call apart */
M1PkS663 *m1_EnemyHooks1D960(M1PkO663 *o, int k);          /* alias of 0x0001D960 */
int    sub_000E3380(void);
__m128 m1_AngleToPoint10A140(M1PkO663 *o, const float *p);   /* regargs o=ESI p=EAX; result in XMM0 */
int    r2_RollAttack(M1PkO663 *o);                          /* regargs: o=EAX */
void   r2_SetComp5ModeB(M1PkO663 *o, int st);               /* regargs: o=ESI st=EDI */
int    aab_Rand(void);

/* 0x0010FD50: sort Jack's distance into four bands (50, 90, 130), note
   whether Jack is under half health, step o's hurt level at half and a
   quarter health (the first time with state 2), take state 6 for kind 1
   outside cutscenes and state 9 when Jack is more than 20 degrees off;
   otherwise a roll attack, or a random weighted pick from the table row
   for band, hurt level, +0x154 and Jack's health. regargs: o=EAX. */
void m1_AiPick10FD50(M1PkO663 *o)
{
    M1PkS663 *s;
    M1PkPick663 *row;
    float dx, dz, d2, a;
    int k, r, acc, i;

    if (o == 0)
        for (;;);
    s = sub_0001D960(o, 5);
    dx = o->pos60[0] - g_playerObj->pos60[0];
    dz = o->pos60[2] - g_playerObj->pos60[2];
    d2 = dz * dz + dx * dx;
    if (2500.0f > d2)
        k = 0;
    else if (8100.0f > d2)
        k = 1;
    else if (16900.0f > d2)
        k = 2;
    else
        k = 3;
    s->band14C = k;
    k = sub_000CF790(m1_stats41FEC0, 1);
    if (k < sub_000CF790(m1_stats41FEC0, 0) / 2)
        s->low158 = 1;
    else
        s->low158 = 0;
    if (s->hurt150 == 0 && s->hpMax58 * 0.5f > s->hp54) {
        s->hurt150 = 1;
        sub_000F3D10b(o, m1_EnemyHooks1D960(o, 5), 2);
        return;
    }
    if (s->hpMax58 * 0.25f > s->hp54)
        s->hurt150 = 2;
    if (o->kind08 == 1 && sub_000E3380() == 0)
        sub_000F3D10(o, s, 6);
    if (s->state6C != 9) {
        a = _mm_cvtss_f32(m1_AngleToPoint10A140(o, g_playerObj->pos60));
        if (-0.34906587f > a || a > 0.34906587f) {
            sub_000F3D10(o, sub_0001D960(o, 5), 9);
            return;
        }
    }
    k = r2_RollAttack(o);
    if (k != 0) {
        s = sub_0001D960(o, 5);
        if (s->state6C == k && (k == 6 || k == 7))
            return;
        sub_000F3D10(o, s, k);
        return;
    }
    row = m1_aiPick319AE8[((s->band14C * 3 + s->hurt150) * 2 + s->f154) * 2 + s->low158];
    r = aab_Rand() % 160;
    for (i = 0, acc = 0; i < 6; i++) {
        if (row[i].weight == 0)
            return;
        if (acc <= r && r < row[i].weight + acc) {
            r2_SetComp5ModeB(o, row[i].state);
            return;
        }
        acc += row[i].weight;
    }
}
