/* Area m1, file 567: text line sprite list draw (0x00023330). Names inferred. */
#include <stdint.h>

typedef struct M1TxtSpr567 {
    float    x, y;               /* +0x00 */
    uint8_t  unk08[0x84];
    uint32_t rgba8C;             /* +0x8C alpha in the top byte */
    uint8_t  unk90[0x0C];
} M1TxtSpr567;                   /* 0x9C bytes */
typedef struct M1TxtPos567 { int16_t x, y; } M1TxtPos567;

/* view of the text block at 0x0037E03C */
typedef struct M1TxtBlk567 {
    int16_t      offX, offY;     /* +0x00 */
    M1TxtPos567  pos[20];        /* +0x04 */
    uint32_t     flags54;        /* +0x54 bit 0: shown */
    uint8_t      unk58[0x28];
    uint8_t      alpha80;        /* +0x80 */
    uint8_t      unk81;
    uint16_t     count82;        /* +0x82 */
    uint8_t      unk84[4];
    M1TxtSpr567  spr[20];        /* +0x88 */
} M1TxtBlk567;

extern M1TxtBlk567 m2_qBase37E03C;               /* 0x0037E03C */
void *m1_TextDraw017C00(void *dl, void *spr);

/* 0x00023330 (regargs dl=EAX): while the text block is shown, place each of
   its sprites at its position plus the block offset, give it the block alpha
   and add it to display list dl. Returns the advanced dl. */
void *sub_00023330(void *dl)
{
    M1TxtSpr567 *s;
    int16_t *py;
    int i;

    if (m2_qBase37E03C.flags54 & 1) {
        if (m2_qBase37E03C.count82 > 0) {
            py = &m2_qBase37E03C.pos[0].y;
            i = 0;
            do {
                s = &m2_qBase37E03C.spr[i];
                s->x = (float)(py[-1] + m2_qBase37E03C.offX);
                s->y = (float)(*py + m2_qBase37E03C.offY);
                ((uint8_t *)&s->rgba8C)[3] = 0;
                s->rgba8C |= (uint32_t)m2_qBase37E03C.alpha80 << 24;
                dl = m1_TextDraw017C00(dl, s);
                py += 2;
                i++;
            } while (i < m2_qBase37E03C.count82);
        }
    }
    return dl;
}
