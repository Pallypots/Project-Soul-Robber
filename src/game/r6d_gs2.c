/* Area r6d, /GS file 2: unsigned number to text (0x0007D630). Names inferred. */
#include <string.h>

void sub_001C7DB0(char *d, const char *s, unsigned n);   /* strncpy */

/* 0x0007D630 (regargs pad=DL width=ECX): write v in the given base (digits
   a-f, or A-F when upper) into dst, at most max bytes. Unless leftAlign is
   set, pad on the left with pad up to width characters. Returns dst advanced
   past the written text. */
char *r6d_FmtNumber(char *dst, unsigned v, unsigned max, unsigned base, int upper, int leftAlign, char pad, int width)
{
    char buf[0x40];
    char *p = buf + 0x3F;
    int cnt = 0;
    unsigned d, len, n;

    *p = 0;
    do {
        d = v % base;
        v /= base;
        cnt++;
        p--;
        if (d < 10)
            d += '0';
        else if (upper)
            d += 'A' - 10;
        else
            d += 'a' - 10;
        *p = (char)d;
    } while (v && p > buf);
    if (!leftAlign && cnt < width) {
        n = width - cnt;
        do
            *--p = pad;
        while (--n);
    }
    len = (unsigned)strlen(p);
    n = len < max ? len : max;
    sub_001C7DB0(dst, p, n);
    return dst + (n < len ? n : len);
}
