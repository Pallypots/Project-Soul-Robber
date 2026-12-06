/* Area m1, file 674: per-kind size scale (0x000A7DD0). Names inferred. */
#include <stdint.h>

typedef struct M1Ob674 { uint8_t unk00[4]; int32_t kind04; uint8_t unk08[8]; float scale10; } M1Ob674;

/* 0x000A7DD0: set o's scale from its kind: 1.0 for most of the 80 kinds; 2.0 for kinds
   28, 51 and 54-56, 1.5 for 29 and 45, 2.5 for 48 and 53, 2.2 for 52. The table is built
   on the stack each call. Stack arg (o). */
void m1_KindScaleA7DD0(M1Ob674 *o)
{
    float t[80];

    t[0] = 1.0f;
    t[1] = 1.0f;
    t[2] = 1.0f;
    t[3] = 1.0f;
    t[4] = 1.0f;
    t[5] = 1.0f;
    t[6] = 1.0f;
    t[7] = 1.0f;
    t[8] = 1.0f;
    t[9] = 1.0f;
    t[10] = 1.0f;
    t[11] = 1.0f;
    t[12] = 1.0f;
    t[13] = 1.0f;
    t[14] = 1.0f;
    t[15] = 1.0f;
    t[16] = 1.0f;
    t[17] = 1.0f;
    t[18] = 1.0f;
    t[19] = 1.0f;
    t[20] = 1.0f;
    t[21] = 1.0f;
    t[22] = 1.0f;
    t[23] = 1.0f;
    t[24] = 1.0f;
    t[25] = 1.0f;
    t[26] = 1.0f;
    t[27] = 1.0f;
    t[28] = 2.0f;
    t[29] = 1.5f;
    t[30] = 1.0f;
    t[31] = 1.0f;
    t[32] = 1.0f;
    t[33] = 1.0f;
    t[34] = 1.0f;
    t[35] = 1.0f;
    t[36] = 1.0f;
    t[37] = 1.0f;
    t[38] = 1.0f;
    t[39] = 1.0f;
    t[40] = 1.0f;
    t[41] = 1.0f;
    t[42] = 1.0f;
    t[43] = 1.0f;
    t[44] = 1.0f;
    t[45] = 1.5f;
    t[46] = 1.0f;
    t[47] = 1.0f;
    t[48] = 2.5f;
    t[49] = 1.0f;
    t[50] = 1.0f;
    t[51] = 2.0f;
    t[52] = 2.20000005f;
    t[53] = 2.5f;
    t[54] = 2.0f;
    t[55] = 2.0f;
    t[56] = 2.0f;
    t[57] = 1.0f;
    t[58] = 1.0f;
    t[59] = 1.0f;
    t[60] = 1.0f;
    t[61] = 1.0f;
    t[62] = 1.0f;
    t[63] = 1.0f;
    t[64] = 1.0f;
    t[65] = 1.0f;
    t[66] = 1.0f;
    t[67] = 1.0f;
    t[68] = 1.0f;
    t[69] = 1.0f;
    t[70] = 1.0f;
    t[71] = 1.0f;
    t[72] = 1.0f;
    t[73] = 1.0f;
    t[74] = 1.0f;
    t[75] = 1.0f;
    t[76] = 1.0f;
    t[77] = 1.0f;
    t[78] = 1.0f;
    t[79] = 1.0f;
    o->scale10 = t[o->kind04];
}
