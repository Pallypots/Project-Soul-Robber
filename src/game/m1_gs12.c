/* Area m1, file gs12 (built with /GS): two-string record file writer. Names inferred. */
#include <stdint.h>

/* A record of two wide strings, each ended by a character with its top bit set. */
typedef struct M1TextRec {
    uint16_t *a;            /* +0x00 */
    uint16_t *b;            /* +0x04 */
    int16_t   tag;          /* +0x08 */
} M1TextRec;

/* File header written before the strings (12 bytes). */
typedef struct M1TextHdr {
    int32_t  zero;          /* +0x00 */
    int32_t  countA;        /* +0x04 */
    int16_t  tag;           /* +0x08 */
} M1TextHdr;

extern const char m1_textDbg26CE64[];
M1TextRec *sub_0005EBA0(int id);
void       sub_0005ECF0(char *path, int id);          /* file name for record id */
int        sub_001A8210(const char *path, int mode, int perm);   /* open */
void       sub_001A8330(int h);                        /* close */
/* Calls the linker folded into the shared "return 0" stub at 0xAD090. */
void       m1_TextDbgAD090(const char *fmt, int v);
void       m1_TextWriteAD090(int h, const void *p, int n);

/* 0x5EF10: write record id to its file: a header (0, length of the first string, tag),
   then both strings one character at a time, terminators included.
   Input id in ECX; written as an ordinary parameter. */
void m1_TextRecSave05EF10(int id) {
    M1TextRec *r = sub_0005EBA0(id);
    const int8_t *p;
    const uint16_t *c;
    char path[64];
    M1TextHdr hdr;
    int na, nb, h;
    for (na = 1, p = (const int8_t *)r->a + 1; *p >= 0; p += 2)
        na++;
    for (nb = 1, p = (const int8_t *)r->b + 1; *p >= 0; p += 2)
        nb++;
    m1_TextDbgAD090(m1_textDbg26CE64, 0x1FF);
    sub_0005ECF0(path, id);
    h = sub_001A8210(path, 0x202, 0x1FF);
    hdr.zero = 0;
    hdr.countA = na;
    hdr.tag = r->tag;
    m1_TextWriteAD090(h, &hdr, 12);
    c = r->a;
    if (na > 0)
        do {
            m1_TextWriteAD090(h, c, 2);
            c++;
        } while (--na);
    c = r->b;
    if (nb > 0)
        do {
            m1_TextWriteAD090(h, c, 2);
            c++;
        } while (--nb);
    sub_001A8330(h);
}
