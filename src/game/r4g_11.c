/* Area r4g, group 11: vertex packet chain builder (0x001B8900). Names inferred. */
#include "r4g.h"

uint32_t *sub_001B7580(int a5, uint32_t *head, int a3, int a2, int a4, int a6, int *count);
void sub_001B8870(uint32_t *dst, int reg, int n);

/* 0x001B8900: write the packet header for a vertex batch at pk (0x001B7580 builds the
   chain and reports how many vertices it holds), then split the vertices into runs of at
   most 36, two shared with the previous run, each run getting its tag words, two register
   writes (0x001B8870) and a data reference into the vertex block; ends with an end tag.
   0x001B7580 takes three register inputs (written as ordinary parameters). */
uint32_t *r4g_VertPacketBuild(uint32_t *pk, int a2, int a3, int a4, int a5, int a6, int *countOut)
{
    int count;
    uint32_t *p = sub_001B7580(a5, pk + 4, a3, a2, a4, a6, &count);
    uint32_t *data = pk + 4;
    uint32_t *s;
    int rem;
    pk[1] = (uint32_t)(uintptr_t)p & 0x0FFFFFFF; /* XBOX32: packet physical address (32-bit GPU word) */
    pk[0] = 0x20000000;
    pk[2] = 0;
    pk[3] = 0;
    *countOut = count;
    if (count == 0)
        return p;
    p[0] = 0x10000001;
    p[1] = 0;
    p[3] = 0x6c010018;
    p[2] = 0x1000101;
    p[4] = 0x24;
    p[5] = 0;
    p[6] = 0;
    p[7] = 0;
    s = p + 8;
    rem = count;
    do {
        int n = 0x24;
        uint32_t *old;
        if ((unsigned)rem <= 0x24)
            n = rem;
        s[0] = 0x10000002;
        s[1] = 0;
        s[2] = 0x1000101;
        s[3] = 0x6c028000;
        sub_001B8870(s + 4, 0x44, n);
        sub_001B8870(s + 8, 0x45, 0);
        s[12] = n | 0x30000000;
        s[15] = (n << 16) | 0x6c008002;
        old = data;
        data += (n - 2) * 4;
        s[13] = (uint32_t)(uintptr_t)old & 0x0FFFFFFF; /* XBOX32: data physical address (32-bit GPU word) */
        s[14] = 0x1000101;
        s[16] = 0x10000000;
        s[17] = 0;
        s[18] = 0;
        s[19] = 0x17000000;
        rem += 2 - n;
        s += 20;
    } while (rem > 2);
    s[0] = 0x60000000;
    s[1] = 0;
    s[2] = 0;
    s[3] = 0;
    return s + 4;
}
