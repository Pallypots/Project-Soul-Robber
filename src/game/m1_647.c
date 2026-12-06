/* Area m1, file 647: trio boss turn toward the others (0x000F8D40). Names inferred. */
#include <stdint.h>

typedef struct M1TrioBody647 { uint8_t unk00[8]; int32_t kind08; uint8_t unk0C[0x48]; float yaw54; uint8_t unk58[8]; float pos60[4]; uint8_t unk70[0x40]; float reachB0; } M1TrioBody647;
typedef struct M1TrioObj647 { uint8_t unk00[0x6C]; int32_t mode6C; uint8_t unk70[0x1C]; M1TrioBody647 *body8C; } M1TrioObj647;
extern float m1_frameUnits42C858;       /* 0x0042C858 */
M1TrioObj647 *r4i_GetMgr(void);         /* 0x00100110 */
M1TrioObj647 *sub_000FBAF0(void);
M1TrioObj647 *sub_000FE3D0(void);
void  sub_001AD9F0(float *d, const float *a, const float *b);
float sub_001A3F50(float x);
float sub_000F7720(void *o, const void *pt);

/* 0x000F8D40: in modes 7-10, turn trio member o's body toward each of the
   other two members (by its kind 3, 4 or 5) that is within 1.3 times its
   reach and lies between -55 and +55 degrees of its facing, at 3.5 degrees
   per unit, wrapping the yaw past pi. regargs: o=EAX. */
void m1_TrioMove0F8D40(M1TrioObj647 *o)
{
    M1TrioBody647 *b = o->body8C;
    M1TrioBody647 *t[2];
    float d[4];
    float reach, a;
    int i, k;

    k = o->mode6C;
    if (k != 7 && k != 8 && k != 9 && k != 10)
        return;
    k = b->kind08;
    if (k == 3) {
        t[0] = r4i_GetMgr()->body8C;
        t[1] = sub_000FBAF0()->body8C;
    } else if (k == 4) {
        t[0] = sub_000FE3D0()->body8C;
        t[1] = sub_000FBAF0()->body8C;
    } else if (k == 5) {
        t[0] = sub_000FE3D0()->body8C;
        t[1] = r4i_GetMgr()->body8C;
    }
    reach = b->reachB0 * 1.3f;
    for (i = 0; i < 2; i++) {
        sub_001AD9F0(d, b->pos60, t[i]->pos60);
        if (!(reach > sub_001A3F50(d[2] * d[2] + d[1] * d[1] + d[0] * d[0])))
            continue;
        a = sub_000F7720(b, t[i]->pos60);
        if (!(0.959931076f > a))
            continue;
        if (a > -0.959931076f) {
            b->yaw54 += m1_frameUnits42C858 * 0.0610865243f;
            if (b->yaw54 > 3.14159274f)
                b->yaw54 -= 6.28318548f;
        }
    }
}
