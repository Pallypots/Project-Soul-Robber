/* Area r1b, file 17: push the file record stack (0x00013040). Names inferred. */
#include "r1b.h"

/* 0x00013040: shift file records 0..5 down to 1..6 (buffer words and name)
   and clear record 0's buffer, making room for a new current file. The
   volatile walk pointer keeps the record base unbiased and the signed jg
   compare; a second read of it keeps the name-copy distance computed at
   run time, but cl folds the +8 into it (waiver imm:0x8, address folding,
   precedent r1j_CamInit); a volatile source pointer keeps the last copy's
   store-then-bump order. Also known as sub_00013040. */
void r1d_PushFile(void)
{
    uint8_t *q;
    R1bFileRec *r;
    const char *s;
    int32_t d;
    char c;

    q = (uint8_t *)&r1b_files4326A0[6];
    do {
        uint8_t *volatile vq = q;
        r = (R1bFileRec *)vq;
        r->end = r[-1].end;
        r->buf = r[-1].buf;
        s = r[-1].name;
        d = (uint8_t *)vq - (uint8_t *)s + 8;
        do {
            c = *s;
            ((char *)s)[d] = c;
            s++;
        } while (c);
        q -= sizeof(R1bFileRec);
    } while ((int32_t)q > (int32_t)&r1b_files4326A0[1]);
    r1b_files4326A0[1].end = r1b_files4326A0[0].end;
    r1b_files4326A0[1].buf = r1b_files4326A0[0].buf;
    {
        const char *volatile vs = r1b_files4326A0[0].name;
        do {
            c = *vs;
            ((char *)vs)[0x208] = c;
            vs++;
        } while (c);
    }
    r1b_files4326A0[0].buf = 0;
}
