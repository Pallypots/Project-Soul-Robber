/* Area r6d: string and character loading helpers around 0x0007D4A0-0x0007E9A2 (r6d_13). Names inferred. */
#include "r6d.h"

/* 0x0007D4A0: copy at most max bytes of src (without its terminator) to dst;
   returns dst advanced past the copied bytes.
   regargs: max=EAX src=EBX */
char *r6d_CopyN(char *dst, unsigned max, const char *src)
{
    unsigned len = (unsigned)strlen(src);
    unsigned n = len < max ? len : max;
    sub_001C7DB0(dst, src, n);
    return dst + (n < len ? n : len);
}

/* 0x0007D630: number formatter (not decompiled yet).  regargs: pad=DL width=ECX */
extern const char r6d_strSpace26BF24[];   /* " " */
extern const char r6d_strPlus26F68C[];    /* "+" */
char *r6d_FmtNumber(char *dst, unsigned v, unsigned max, int base, int upper, int prec, char pad, int width);

/* r6d_CopyN with the length of a one-character literal folded (inlined by the original). */
static __forceinline char *r6d_Copy1(char *dst, unsigned max, const char *src)
{
    unsigned len = 1;
    unsigned n = len < max ? len : max;
    sub_001C7DB0(dst, src, n);
    return dst + (n < len ? n : len);
}

/* 0x0007D7B0: write the sign prefix (mode 1: space, mode 2: plus) then format the number.
   regargs: mode=EAX dst=EDX max=ECX */
char *r6d_FmtSigned(int mode, char *dst, unsigned max, unsigned v, int base, int upper, char pad, int prec, int width)
{
    char *p = dst;
    switch (mode) {
    case 1:
        p = r6d_Copy1(dst, max, r6d_strSpace26BF24);
        max += dst - p;
        break;
    case 2:
        p = r6d_Copy1(dst, max, r6d_strPlus26F68C);
        max += dst - p;
        break;
    }
    return r6d_FmtNumber(p, v, max, base, upper, prec, pad, width);
}

/* 0x0007E910: load a character resource into an object and make sure its effect list exists.
   calls 0x0007E680 with EDI=table; 0x0007E720 with EBX=o->chr */
void r6d_CharLoad(R6dCharObj *o, void *a, int b, int c)
{
    void *h = sub_0008FDC0(a, b, c);
    void *res = r6b_FwdHolderData(&h);
    R6dChar *chr;
    r6b_ResLoad(res);
    r6d_TableFirstFree(r6b_ResLoaded(res), (void **)&o->chr);
    sub_0007E720(r6b_ResTableEntry(res), o->chr);
    chr = o->chr;
    if (!chr->effects) {
        chr->effects = a6b_AllocAt(1, 4, 0x10, 0x263, a6b_srcYCharacter);
        sub_0003D860(chr->effects);
    }
}
