#ifndef M1_NODEMGR_H
#define M1_NODEMGR_H
#include <stdint.h>
/* Model node manager (0x001B61B0 family): a count of 0x12C-byte nodes, the node
   array, and a colour scale applied to every node's material colours. */
typedef struct M1NodeMat { uint8_t unk00[0x84]; uint8_t col84[8]; } M1NodeMat;   /* two RGBA sets */
typedef struct M1Node {
    uint8_t    unk000[0x110];
    uint8_t    col110[8];      /* +0x110 tinted colours */
    M1NodeMat *mat118;         /* +0x118 */
    uint8_t    unk11C[0x12C - 0x11C];
} M1Node;
typedef struct M1NodeMgr {
    uint8_t  unk00[0xB0];
    uint32_t nB0;              /* +0xB0 */
    M1Node  *nodesB4;          /* +0xB4 */
    uint8_t  unkB8[4];
    float    tint[4];          /* +0xBC r, g, b, a */
} M1NodeMgr;
void m1_NodesTint1B6310(M1NodeMgr *m, float r, float g, float b, float a);   /* 0x001B6310 */
#endif
