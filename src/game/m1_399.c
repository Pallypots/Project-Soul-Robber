/* Area m1, file 399: string assign from a character pointer (own file so 0x1A3AD0 is called, not inlined). Names inferred. */
#include <intrin.h>
#include "m1_str.h"

/* 0x001A3BC0: make s a copy of the n characters at p. When p points inside s's own text,
   it becomes a partial assign from s itself (0x1A3AD0). Grows s when needed; returns s.
   thiscall: s=ECX; EDX unused. */
M1String *__fastcall m1_StrAssignPtr1A3BC0(M1String *s, int unusedEdx, const char *p, uint32_t n)
{
    uint32_t volatile zero = 0;   /* keeps the unsigned "n > 0" test (jbe) */
    if (p >= M1_STR_PTR(s) && M1_STR_PTR(s) + s->size > p)
        return m1_StrAssignSub1A3AD0(s, 0, s, (uint32_t)(p - M1_STR_PTR(s)), n);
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
        const unsigned char *src = (const unsigned char *)p;
        __movsd((unsigned long *)d, (const unsigned long *)src, n >> 2);
        __movsb(d + (n - (n & 3)), src + (n - (n & 3)), n & 3);   /* continue after the dword copy */
        s->size = n;
        M1_STR_PTR(s)[n] = 0;
    }
    return s;
}
