/* Area m1, file 397: string erase. Names inferred. */
#include "m1_str.h"

/* 0x001A38C0: erase up to n characters starting at pos (throws out_of_range when pos is past
   the end), slide the tail down, shrink and re-terminate; returns the string.
   thiscall: s=ECX; EDX unused. */
M1String *__fastcall m1_StrErase1A38C0(M1String *s, int unusedEdx, uint32_t pos, uint32_t n)
{
    uint32_t left;
    uint32_t volatile zero = 0;   /* keeps the unsigned "0 < n" test (jbe) that our cl turns into jne */
    if (s->size < pos)
        sub_001D1087();
    left = s->size - pos;
    if (left < n)
        n = left;
    if (n > zero) {
        sub_001C84B0(M1_STR_PTR(s) + pos, M1_STR_PTR(s) + pos + n, left - n);
        s->size -= n;
        M1_STR_PTR(s)[s->size] = 0;
    }
    return s;
}
