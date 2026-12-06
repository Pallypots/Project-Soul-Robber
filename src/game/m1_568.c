/* Area m1, file 568: grab-range test (0x0017CF40). Names inferred. */
#include <stdint.h>

typedef struct M1Pos568 { uint8_t unk00[0x60]; float pos60[4]; } M1Pos568;
typedef struct M1Jnt568 { uint8_t unk00[0x70]; float pos70[4]; } M1Jnt568;
typedef struct M1Kind568 { uint8_t unk00[8]; int32_t kind08; } M1Kind568;
typedef struct M1Ent568 { uint8_t unk00[0x30]; M1Kind568 *k30; } M1Ent568;
typedef struct M1Grab568 {
    M1Pos568 *target00;          /* +0x00 */
    uint8_t   unk04[0x24];
    float     power28;           /* +0x28 */
} M1Grab568;

M1Ent568 *sub_000E23F0(int a, int b);
M1Jnt568 *sub_0001D0F0(M1Ent568 *e, int joint);
void  sub_001AD9F0(float *d, const float *a, const float *b);     /* d = a - b */
float sub_000F5F10(const float *v);                               /* length */

/* 0x0017CF40 (regargs g=ESI): 1 when g has a target, enough power, entity
   (3, 7) is of kind 0x23/0x24/0x25/0x27 and its joint 12 is within 10 units
   of the target; else 0. */
int sub_0017CF40(M1Grab568 *g)
{
    M1Pos568 *t = g->target00;
    M1Jnt568 *j;
    int k;
    float d[4];

    if (!t)
        return 0;
    j = sub_0001D0F0(sub_000E23F0(3, 7), 0xC);
    if (0.07f > g->power28)
        return 0;
    k = sub_000E23F0(3, 7)->k30->kind08;
    if (k != 0x23 && k != 0x24 && k != 0x25 && k != 0x27)
        return 0;
    sub_001AD9F0(d, j->pos70, t->pos60);
    if (sub_000F5F10(d) > 10.0f)
        return 0;
    return 1;
}
