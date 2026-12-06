/* Area m1: object and work block of the scatter/pulse step 0x0010E8B0. Names inferred. */
#ifndef M1_SCATTER_H
#define M1_SCATTER_H
#include <stdint.h>

typedef struct M1ScatMesh { uint8_t unk00[0xE8]; float fE8; } M1ScatMesh;       /* +0xE8 glow */
typedef struct M1ScatPart { uint8_t unk00[0xC4]; M1ScatMesh *meshC4; } M1ScatPart;
typedef struct M1ScatNode { uint8_t unk00[0x20]; M1ScatPart *part20; } M1ScatNode;
typedef struct M1ScatAnim { uint8_t unk00[8]; int32_t kind08; uint8_t unk0C[8]; void *p14; } M1ScatAnim;

typedef struct M1ScatObj {
    uint8_t  unk00[0x30];
    M1ScatAnim *anim30;        /* +0x30 */
    uint8_t  unk34[0x60 - 0x34];
    float    f60, f64, f68;    /* +0x60 position */
} M1ScatObj;

typedef struct M1ScatWork {
    uint8_t  unk00[0x68];
    float    t68;              /* +0x068 timer */
    uint8_t  unk6C[0xC8 - 0x6C];
    M1ScatNode *nodeC8;        /* +0x0C8 */
    uint8_t  unkCC[0xE0 - 0xCC];
    void    *hE0;              /* +0x0E0 attached handle */
    int32_t  sndE4;            /* +0x0E4 sound, -1 = none */
    uint8_t  unkE8[0x188 - 0xE8];
    int32_t  count188;         /* +0x188 */
    float    next18C;          /* +0x18C */
} M1ScatWork;

#endif
