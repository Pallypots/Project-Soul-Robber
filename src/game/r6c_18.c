/* Area r6c, file 18: text append with substitution (0x00076760). Names inferred. */
#include "r6c.h"

/* Index of the last byte of the character starting at s[i] (control code 4
   takes one argument byte, 7 one or, before 5, three; codes at or above the
   font's single-byte count are two bytes). */
static __forceinline int r6c_TextCharEnd(const uint8_t *s, int i)
{
    int j = i;
    switch (s[i]) {
    case 4:
        j = i + 1;
        break;
    case 7:
        j = i + 1;
        if (s[i + 1] == 5)
            j += 2;
        break;
    case 1: case 2: case 3: case 5: case 6:
        break;
    default:
        if ((uint16_t)s[i] >= r6c_textFont->singleCount)
            j = i + 1;
        break;
    }
    return j;
}

/* 0x00076760: append encoded text s to t up to its end or a page break (6),
   replacing each control code 7 followed by 3 with the text sub; then
   terminate the buffer and recount the visible characters of the page.
   Hangs when s or sub is NULL. */
void r6c_TextAppend(R6cText *t, const uint8_t *s, const uint8_t *sub)
{
    const uint8_t *p;
    const uint8_t *src;
    uint8_t *d;
    int i, n;

    if (!s)
        for (;;) ;
    if (!sub)
        for (;;) ;
    i = 0;
    if (s[0] != 0) {
        p = s;
        do {
            if (*p == 6)
                break;
            if (*p == 7 && s[i + 1] == 3) {
                src = sub;
                n = r6c_TextLen(sub);
            } else {
                src = p;
                n = r6c_TextCharEnd(s, i) - i + 1;
            }
            d = &t->buf[t->len];
            __movsd((unsigned long *)d, (const unsigned long *)src, (unsigned)n >> 2);
            __movsb(d + (n - (n & 3)), src + (n - (n & 3)), n & 3);
            t->len += n;
            i = r6c_TextCharEnd(s, i) + 1;
            p = s + i;
        } while (*p != 0);
    }
    t->buf[t->len] = 0;
    t->pageChars = r6c_TextPageChars(t);
}
