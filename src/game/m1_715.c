/* Area m1, file 715: double-buffered stream read step (0x00051220). Names inferred. */
#include <stdint.h>

typedef struct M1SbSlot {
    void    *buf;               /* +0x00 */
    uint32_t cap;               /* +0x04 */
    uint32_t len;               /* +0x08 bytes read into it */
} M1SbSlot;
typedef struct M1SbBuf {
    int32_t *file00;            /* +0x00 -> handle */
    uint32_t size04;            /* +0x04 total size */
    uint32_t pos08;             /* +0x08 bytes consumed */
    uint32_t idx0C;             /* +0x0C slot being consumed */
    M1SbSlot slot10[2];         /* +0x10 */
} M1SbBuf;
typedef struct M1SbStream { uint8_t unk00[0x18]; M1SbBuf *buf18; } M1SbStream;

int  sub_001A8500(int h, int which, void *out);
void sub_00031090(M1SbStream *s, void *data, uint32_t len);
/* regargs: h=ESI n=EDI */
uint32_t sub_0004FBF0(int32_t *h, uint32_t n, void *dst);

/* 0x00051220: waits for the pending read, hands the filled slot to
   0x00031090, advances the position and, while data is left, starts
   reading the next part (at most the slot's size) into the other slot.
   The wait writes its byte count into the argument slot, as the original
   does. Returns 0. */
int m1_StreamStep51220(M1SbStream *s)
{
    M1SbStream *self = s;
    M1SbBuf *b = s->buf18;
    uint32_t i, n;

    if (b->pos08 >= b->size04)
        return 0;
    while (sub_001A8500(*b->file00, 1, &s))
        ;
    sub_00031090(self, b->slot10[b->idx0C].buf, b->slot10[b->idx0C].len);
    b->pos08 += b->slot10[b->idx0C].len;
    if (b->pos08 < b->size04) {
        i = b->idx0C ^ 1;
        b->idx0C = i;
        n = b->size04 - b->pos08;
        if (n > b->slot10[i].cap)
            n = b->slot10[i].cap;
        b->slot10[b->idx0C].len = sub_0004FBF0(b->file00, n, b->slot10[i].buf);
    }
    return 0;
}
