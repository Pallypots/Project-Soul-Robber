/* Area m1, file 731: open a file and start reading it whole (0x001A3D60). Names inferred. */
#include <stdint.h>
#include "m1_str.h"

typedef struct M1File731 {
    M1String  name;             /* +0x00 */
    uint32_t  flags1C;          /* +0x1C */
    void     *handle20;         /* +0x20 */
    uint32_t  size24;           /* +0x24 */
    uint32_t  cap28;            /* +0x28 size rounded up to 2 KB */
    void     *buf2C;            /* +0x2C */
    int32_t   done30;           /* +0x30 */
    int32_t   err34;            /* +0x34 */
    uint32_t  read38;           /* +0x38 */
    uint8_t   ov3C[0x10];       /* +0x3C OVERLAPPED */
    struct M1File731 *self4C;   /* +0x4C (OVERLAPPED hEvent slot) */
} M1File731;

void *__stdcall sub_001BCD0D(const char *name, uint32_t access, uint32_t share, void *sec,
                             uint32_t disp, uint32_t attrs, void *tmpl);   /* CreateFileA */
uint32_t __stdcall sub_001BCCD2(void *h, uint32_t *hi);                     /* GetFileSize */
int  __stdcall sub_001BCC81(void *h, void *buf, uint32_t n, void *ov, void *done);   /* ReadFileEx */
int  __stdcall sub_001BC813(void *h, void *buf, uint32_t n, uint32_t *got, void *ov); /* ReadFile */
int  __stdcall sub_001BC741(void);                                          /* GetLastError */
int  __stdcall sub_001BC6FD(void *h);                                       /* CloseHandle */
void *sub_001A8630(uint32_t n);
void  sub_001AA1D0(void *p);
void  a1a_SetMode(void);
M1String *__fastcall m1_StrAssignPtr1A3BC0(M1String *s, int unusedEdx, const char *p, uint32_t n);

/* 0x001A3D60: opens name (flag 2 read, 4 write/open-always, 8
   overlapped unbuffered), allocates a 2 KB-rounded buffer, remembers the
   name and flags and starts reading the whole file (overlapped with the
   0x001A3800 completion routine, else synchronously, setting done).
   Returns 0, or the error (2 not found, 0xE no memory, else GetLastError)
   after freeing the buffer and closing the file. thiscall: f=ECX; EDX unused. */
int __fastcall m1_FileOpen1A3D60(M1File731 *f, int unusedEdx, const char *name, uint32_t flags)
{
    uint32_t ov = flags & 8;
    volatile uint32_t access = 0;   /* volatile: cl would build 0x80000000 by shifting bit 1 */
    volatile uint32_t vf = flags;   /* keeps the plain bit-2 test */
    volatile uint32_t q;        /* keeps the >>11 <<11 pair */
    const char *e;

    if (vf & 2)
        access = 0x80000000;
    if (flags & 4)
        access |= 0x40000000;
    f->handle20 = sub_001BCD0D(name, access, 1, 0, (flags & 4 ? 1 : 0) + 3, ov ? 0x60000000 : 0, 0);
    if (f->handle20 == (void *)-1) {
        f->err34 = 2;
        return 2;
    }
    f->size24 = sub_001BCCD2(f->handle20, 0);
    q = (f->size24 + 0x7FF) >> 11;
    f->cap28 = q << 11;
    f->buf2C = sub_001A8630(f->cap28);
    if (!f->buf2C) {
        f->err34 = 0xE;
        goto close;
    }
    for (e = name; *e; e++)
        ;
    m1_StrAssignPtr1A3BC0(&f->name, 0, name, (uint32_t)(e - name));
    f->flags1C = flags;
    if (ov) {
        f->self4C = f;
        if (sub_001BCC81(f->handle20, f->buf2C, f->cap28, f->ov3C, (void *)a1a_SetMode))
            return 0;
    } else if (sub_001BC813(f->handle20, f->buf2C, f->cap28, &f->read38, f->ov3C)) {
        f->done30 = 1;
        return 0;
    }
    f->err34 = sub_001BC741();
    if (f->buf2C) {
        sub_001AA1D0(f->buf2C);
        f->buf2C = 0;
    }
close:
    if (f->handle20 != (void *)-1) {
        sub_001BC6FD(f->handle20);
        f->handle20 = (void *)-1;
    }
    return f->err34;
}
