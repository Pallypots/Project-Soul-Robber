/* Area m1, file 398: string assign from part of another string. Names inferred. */
#include <intrin.h>
#include "m1_str.h"

/* 0x001A3AD0: make s a copy of n characters of r starting at pos (throws out_of_range when
   pos is past r's end; n is clipped to what r has). Assigning from itself erases around the
   kept part instead. Grows s when its capacity is too small; returns s.
   thiscall: s=ECX; EDX unused. */
M1String *__fastcall m1_StrAssignSub1A3AD0(M1String *s, int unusedEdx, const M1String *r, uint32_t pos, uint32_t n)
{
    uint32_t volatile zero = 0;   /* keeps the unsigned "n > 0" test (jbe) */
    if (r->size < pos)
        sub_001D1087();
    if (r->size - pos < n)
        n = r->size - pos;
    if (s == r) {
        m1_StrErase1A38C0(s, 0, pos + n, (uint32_t)-1);
        m1_StrErase1A38C0(s, 0, 0, pos);
        return s;
    }
    if (n > (uint32_t)-2)
        sub_001D1144();
    if (s->cap < n) {
        sub_001A3940(s, 0, n, s->size);
    } else if (n == 0) {
        s->size = 0;
        M1_STR_PTR(s)[0] = 0;
        return s;
    }
    if (n > zero) {
        unsigned char *d = (unsigned char *)M1_STR_PTR(s);
        const unsigned char *src = (const unsigned char *)M1_STR_PTR(r) + pos;
        __movsd((unsigned long *)d, (const unsigned long *)src, n >> 2);
        __movsb(d + (n - (n & 3)), src + (n - (n & 3)), n & 3);   /* continue after the dword copy */
        s->size = n;
        M1_STR_PTR(s)[n] = 0;
    }
    return s;
}

