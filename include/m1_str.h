#ifndef M1_STR_H
#define M1_STR_H
/* Statically linked Dinkumware-style string used by area m1: inline buffer when the capacity
   is under 16, else a heap pointer. m1_220.c still carries a per-file copy (M1Str) to merge. */
#include <stdint.h>

typedef struct M1String {
    void    *alloc;         /* +0x00 */
    union {
        char  buf[16];      /* +0x04  inline (cap < 16) */
        char *ptr;          /* +0x04  heap   (cap >= 16) */
    } data;
    uint32_t size;          /* +0x14 */
    uint32_t cap;           /* +0x18 */
} M1String;

#define M1_STR_PTR(s) ((s)->cap < 16 ? (s)->data.buf : (s)->data.ptr)

void  sub_001D1087(void);                                       /* 0x001D1087 throw out_of_range */
void *sub_001C84B0(void *d, const void *s, uint32_t n);         /* 0x001C84B0 memmove */
void  sub_001D1144(void);                                       /* 0x001D1144 throw length_error */
/* Member functions (thiscall, s in ECX) written as __fastcall with an unused EDX. */
void      __fastcall sub_001A3940(M1String *s, int unusedEdx, uint32_t newCap, uint32_t keep);  /* 0x001A3940 grow */
M1String *__fastcall m1_StrErase1A38C0(M1String *s, int unusedEdx, uint32_t pos, uint32_t n);   /* 0x001A38C0 */
M1String *__fastcall m1_StrAssignSub1A3AD0(M1String *s, int unusedEdx, const M1String *r, uint32_t pos, uint32_t n);   /* 0x001A3AD0 */

#endif
