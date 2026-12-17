/* Area m1, /GS file 29: packed stream file loader (0x000512D0). Names inferred. */
#include <stdint.h>
#include <string.h>

typedef struct M1Str16_29 { uint32_t w[4]; } M1Str16_29;
typedef struct M1Str4_29 { uint32_t w; } M1Str4_29;
typedef struct M1File29 { int32_t h; int32_t pos; } M1File29;
typedef struct M1SbSlot29 { void *buf; uint32_t cap; uint32_t len; } M1SbSlot29;
typedef struct M1SbBuf29 {
    M1File29  *file00;          /* +0x00 */
    uint32_t   size04;          /* +0x04 total size */
    uint32_t   pos08;           /* +0x08 bytes consumed */
    uint32_t   idx0C;           /* +0x0C slot being consumed */
    M1SbSlot29 slot10[2];       /* +0x10 */
} M1SbBuf29;
typedef struct M1Bits29 { uint8_t raw[0x1C]; } M1Bits29;
typedef struct M1Stream29 {
    int32_t busy0; const char *name4; uint8_t unk08[4]; int32_t rawC;
    int32_t size10; int32_t pos14; void *buf18; int32_t state1C;
} M1Stream29;

extern const M1Str16_29 m2_strStmDir26B83C;
extern const M1Str4_29  m2_strLz26B830;
extern const char       m1_srcTag26B84C[];
extern M1Stream29       m1_streams2C8900[0x21E];
extern int32_t          r1e_mId3E0DBC;
extern M1Stream29      *a30_curSlot;

int      sub_001A8210(const char *path, int mode);
void    *a50_Alloc(int kind, int size, int a, int b);
int      r1_FileReadWait(M1File29 *f /*ESI*/, uint32_t n /*EBX*/, void *buf);
uint32_t r1_FileRead(M1File29 *f /*ESI*/, uint32_t n /*EDI*/, void *buf);
void     a3b_Rec1CReset(M1Bits29 *r);
void     a3b_Rec14Init(M1Bits29 *r, void *buf, uint32_t len);
void    *a5b_AllocCur(int size, const void *a, int b);
uint32_t r1c_Unpack(M1Bits29 *b, void *dst, int (*fill)(void *), M1SbBuf29 *d18);
int      m1_StreamStep51220(void *s);
void     a5b_HeapOp47640(void *p);
void     r4b_FileClose(int fd);

/* 0x000512D0: opens "<stm dir><name>.lz" for stream entry i, reads it
   through two half-size buffers (one 512 KB buffer at most) and unpacks
   it into dst (allocated at the rounded unpacked size when dst is 0).
   Marks the entry loaded and makes the current entry current again.
   Returns -1 if the file cannot be opened, else 0. */
int m1_StmLoadLz0512D0(int i, void *dst)
{
    char path[0x100];
    M1Bits29 bits;
    M1File29 f;
    M1SbBuf29 sb;
    uint32_t size, cap, n;
    uint8_t *buf;
    int out;
    char *d;

    *(M1Str16_29 *)path = m2_strStmDir26B83C;
    strcat(path, m1_streams2C8900[i].name4);
    for (d = path; *d; d++)
        ;
    *(M1Str4_29 *)d = m2_strLz26B830;
    f.h = sub_001A8210(path, 0x8001);
    f.pos = 0;
    if (f.h < 0) {
        volatile int bad = -1;
        return bad;
    }
    size = m1_streams2C8900[i].size10;
    cap = (size + 15) & ~15u;
    if ((int)cap >= 0x80000)
        cap = 0x80000;
    buf = (uint8_t *)a50_Alloc(10, cap, 0, 0);
    sb.file00 = &f;
    sb.size04 = size;
    sb.pos08 = 0;
    sb.slot10[1].len = 0;
    sb.slot10[0].len = 0;
    sb.slot10[0].buf = buf;
    if ((int)size > 0x80000) {
        cap = (int)cap / 2;
        sb.slot10[1].buf = buf + cap;
        sb.slot10[1].cap = cap;
    } else {
        sb.slot10[1].buf = buf;
        sb.slot10[1].cap = 0;
    }
    sb.idx0C = 0;
    sb.slot10[0].cap = cap;
    sb.slot10[sb.idx0C].len = r1_FileReadWait(&f, size > cap ? cap : size, buf);
    a3b_Rec1CReset(&bits);
    a3b_Rec14Init(&bits, sb.slot10[sb.idx0C].buf, sb.slot10[sb.idx0C].len);
    sb.pos08 += sb.slot10[sb.idx0C].len;
    if (i < 0 && i >= 0x21E)
        out = 0;
    else
        out = (m1_streams2C8900[i].rawC + 15) & ~15;
    if (sb.pos08 < sb.size04) {
        n = sb.size04 - sb.pos08;
        if (n > sb.slot10[1].cap)
            n = sb.slot10[1].cap;
        sb.idx0C = 1;
        sb.slot10[sb.idx0C].len = r1_FileRead(&f, n, sb.slot10[1].buf);
    }
    if (dst == 0)
        dst = a5b_AllocCur(out, m1_srcTag26B84C, 0x54D);
    r1c_Unpack(&bits, dst, m1_StreamStep51220, &sb);
    a5b_HeapOp47640(buf);
    m1_streams2C8900[i].buf18 = dst;
    m1_streams2C8900[i].state1C = 1;
    {
        int32_t id = r1e_mId3E0DBC;
        if (id >= 0 && *(volatile int32_t *)&id < 0x21E)   /* keeps the signed two-sided test */
            a30_curSlot = &m1_streams2C8900[id];
    }
    r4b_FileClose(f.h);
    return 0;
}
