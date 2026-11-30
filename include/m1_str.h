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

#endif
