/* Area r4g: skinned mesh drawn by 0x001B8A50 (fields it touches). Names inferred. */
#ifndef R4G_SKIN_H
#define R4G_SKIN_H
#include <stdint.h>

typedef struct R4gSkinMesh {
    uint8_t  unk000[0x40];
    uint8_t  verts40[0xB4 - 0x40];    /* +0x040 vertex source */
    int32_t  hiddenB4;                /* +0x0B4 */
    uint8_t  unkB8[0xC0 - 0xB8];
    void    *nodesC0;                 /* +0x0C0 */
    uint8_t  unkC4[0xCC - 0xC4];
    int32_t  texCC;                   /* +0x0CC */
    float   *lightD0;                 /* +0x0D0 light direction (w kept) */
    uint8_t  unkD4[4];
    float    colorD8[3];              /* +0x0D8 */
    float    alphaE4;                 /* +0x0E4 (colorD8 w) */
    int32_t  blendE8;                 /* +0x0E8 */
    int32_t  blendEC;                 /* +0x0EC */
    uint8_t  unkF0[4];
    int32_t  vertCountF4;             /* +0x0F4 */
    uint8_t  unkF8[0x100 - 0xF8];
    uint8_t  index100[4];             /* +0x100 */
} R4gSkinMesh;

#endif
