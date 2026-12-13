/* Area m3, file 48: light element list builder (0xD6F80). Names inferred. */
#include <stdint.h>

/* Per-file views. */
typedef struct M3Blk48 { uint32_t w[8]; } M3Blk48;          /* 32-byte block copied whole */
typedef struct M3V3_48 { float x, y, z; } M3V3_48;          /* 12-byte vector copied whole */
typedef struct M3Src48 {
    uint8_t  unk00[8];
    int32_t  id08;              /* +0x08 */
    uint8_t  unk0C[0x24 - 0x0C];
    M3Blk48  blk24;             /* +0x24 */
    uint8_t  unk44[0x3BC - 0x44];
    M3V3_48  pos3BC;            /* +0x3BC */
} M3Src48;
typedef struct M3Node48 { uint8_t unk00[0x20]; struct M3Node48 *next20; } M3Node48;
typedef struct M3List48 { uint8_t unk00[0x10]; M3Node48 *first10; } M3List48;
typedef struct M3Elem48 {       /* 0x4C bytes */
    uint8_t  hdr00[0x10];       /* set up by 0x82F20 */
    M3Blk48  blk10;             /* +0x10 */
    M3V3_48  pos30;             /* +0x30 */
    M3Src48 *src3C;             /* +0x3C */
    int32_t  id40;              /* +0x40 */
    int32_t  i44;               /* +0x44 */
    float    f48;               /* +0x48 */
} M3Elem48;

void *sub_00053AB0(int size, int a, int line);
void  sub_00082F20(M3Elem48 *e, void *fn);
void  sub_00082F40(M3Node48 *n, M3Elem48 *e);
int   m3_LightCmdD5B80(void *a, void *b);

/* 0x000D6F80: give every node of the list its own element (one 0x4C-byte
   array from 0x53AB0) wired to 0xD5B80 and filled from src: its 32-byte
   block, position, the source itself and its id. The element pointer lives
   in memory like the original (volatile) while +0x30 is walked separately. */
void m3_LightElems0D6F80(M3Src48 *src, M3List48 *l)
{
    M3Node48 *c;
    M3Elem48 *volatile e;
    M3V3_48 *b;
    M3V3_48 *volatile sv;       /* the original copies through a pointer to +0x3BC */
    int n = 0;

    for (c = l->first10; c; c = c->next20)
        n++;
    e = (M3Elem48 *)sub_00053AB0(n * sizeof(M3Elem48), 0, 0x17E);
    c = l->first10;
    if (!c)
        return;
    b = &e->pos30;
    do {
        sub_00082F20(e, (void *)m3_LightCmdD5B80);
        ((M3Elem48 *)((uint8_t *)b - 0x30))->blk10 = src->blk24;
        sv = &src->pos3BC;
        *b = *sv;
        ((M3Elem48 *)((uint8_t *)b - 0x30))->src3C = src;
        ((M3Elem48 *)((uint8_t *)b - 0x30))->id40 = src->id08;
        ((M3Elem48 *)((uint8_t *)b - 0x30))->i44 = 0;
        ((M3Elem48 *)((uint8_t *)b - 0x30))->f48 = 0.0f;
        sub_00082F40(c, e);
        c = c->next20;
        e = e + 1;
        b = (M3V3_48 *)((uint8_t *)b + sizeof(M3Elem48));
    } while (c);
}
