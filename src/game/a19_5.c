/* Area a19, file 5: fixed two-sprite packet (0x0019C800). Names inferred. */
#include <stdint.h>

/* 0x19C800: write a fixed DMA packet at p (EAX input, written as a
   parameter): alpha and test state, colour 0x80000000, two sprites with
   corners (0x7000..0x7060, 0x8FA0..0x9000) and 0x7900/0x8700, then the test
   register set to 0x5000D. Returns the end of the packet. */
uint32_t *a19_FixedPacket19C800(uint32_t *p)
{
    p[0] = 0x10000000;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0x11000000;
    p[4] = 0x1000000B;
    p[5] = 0;
    p[6] = 0;
    p[7] = 0x5000000B;
    p[8] = 0x3;
    p[9] = 0x10000000;
    p[10] = 0xE;
    p[11] = 0;
    p[12] = 0x44;
    p[13] = 0;
    p[14] = 0x42;
    p[15] = 0;
    p[16] = 0x31001;
    p[17] = 0;
    p[18] = 0x47;
    p[19] = 0;
    p[20] = 0x80000000;
    p[21] = 0x1;
    p[22] = 0x1;
    p[23] = 0;
    p[24] = 0x4;
    p[25] = 0x10034000;
    p[26] = 0x4;
    p[27] = 0;
    p[28] = 0x7000;
    p[29] = 0x7900;
    p[30] = 0;
    p[31] = 0;
    p[32] = 0x7060;
    p[33] = 0x8700;
    p[34] = 0;
    p[35] = 0;
    p[36] = 0x8FA0;
    p[37] = 0x7900;
    p[38] = 0;
    p[39] = 0;
    p[40] = 0x9000;
    p[41] = 0x8700;
    p[42] = 0;
    p[43] = 0;
    p[44] = 0x8001;
    p[45] = 0x10000000;
    p[46] = 0xE;
    p[47] = 0;
    p[48] = 0x5000D;
    p[49] = 0;
    p[50] = 0x47;
    p[51] = 0;
    return p + 52;
}
