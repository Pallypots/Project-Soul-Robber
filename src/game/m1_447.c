/* Area m1, file 447: pick the idle motion for an object kind (0x000A7B70). Names inferred. */
#include <stdint.h>

typedef struct M1MotHost { uint8_t unk00[0x20]; int32_t motions20; } M1MotHost;
typedef struct M1MotObj {
    uint8_t  unk00[4];
    int32_t  kind04;            /* +0x04 */
    uint8_t  unk08[0xD4 - 0x08];
    int32_t  motion0D4;         /* +0x0D4 */
    M1MotHost *host0D8;         /* +0x0D8 */
} M1MotObj;

int aab_Attach36750(M1MotHost *h, int motion);

/* 0x000A7B70: look up kind o->kind04 in an 80-entry table of motion numbers built on the
   stack (-1 for kinds without one) and, when there is one and the host has motions, start
   it and keep the handle. The volatile table keeps the original's one store per entry. */
void m1_KindMotionA7B70(M1MotObj *o)
{
    volatile int32_t t[80];
    int32_t m;
    t[0] = -1;
    t[1] = -1;
    t[2] = -1;
    t[3] = 0;
    t[4] = 1;
    t[5] = -1;
    t[6] = -1;
    t[7] = -1;
    t[8] = -1;
    t[9] = -1;
    t[10] = -1;
    t[11] = -1;
    t[12] = -1;
    t[13] = -1;
    t[14] = -1;
    t[15] = -1;
    t[16] = -1;
    t[17] = -1;
    t[18] = -1;
    t[19] = -1;
    t[20] = -1;
    t[21] = -1;
    t[22] = -1;
    t[23] = 2;
    t[24] = -1;
    t[25] = -1;
    t[26] = -1;
    t[27] = -1;
    t[28] = 3;
    t[29] = 4;
    t[30] = -1;
    t[31] = -1;
    t[32] = -1;
    t[33] = -1;
    t[34] = -1;
    t[35] = -1;
    t[36] = -1;
    t[37] = -1;
    t[38] = -1;
    t[39] = -1;
    t[40] = -1;
    t[41] = -1;
    t[42] = -1;
    t[43] = -1;
    t[44] = -1;
    t[45] = 0xe;
    t[46] = -1;
    t[47] = 0xf;
    t[48] = 0x10;
    t[49] = -1;
    t[50] = -1;
    t[51] = 5;
    t[52] = 6;
    t[53] = 7;
    t[54] = 8;
    t[55] = 9;
    t[56] = 0x11;
    t[57] = -1;
    t[58] = 0x12;
    t[59] = -1;
    t[60] = 0x13;
    t[61] = -1;
    t[62] = -1;
    t[63] = -1;
    t[64] = -1;
    t[65] = -1;
    t[66] = -1;
    t[67] = -1;
    t[68] = -1;
    t[69] = -1;
    t[70] = -1;
    t[71] = -1;
    t[72] = -1;
    t[73] = -1;
    t[74] = -1;
    t[75] = 0x14;
    t[76] = -1;
    t[77] = -1;
    t[78] = -1;
    t[79] = -1;
    m = t[o->kind04];
    if (m >= 0 && o->host0D8 && o->host0D8->motions20)
        o->motion0D4 = aab_Attach36750(o->host0D8, m);
}
