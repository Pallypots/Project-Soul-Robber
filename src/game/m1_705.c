/* Area m1, file 705: string assign from a C string (0x001A3CB0). Own file so 0x1A3BC0 is called, not inlined. Names inferred. */
#include <string.h>
#include "m1_str.h"

M1String *__fastcall m1_StrAssignPtr1A3BC0(M1String *s, int unusedEdx, const char *p, uint32_t n);

/* 0x001A3CB0: assign the C string p (its strlen) to s; returns s.
   thiscall: s=ECX; EDX unused (precedent m1_399). */
M1String *__fastcall m1_StrAssignCStr1A3CB0(M1String *s, int unusedEdx, const char *p)
{
    return m1_StrAssignPtr1A3BC0(s, 0, p, strlen(p));
}
