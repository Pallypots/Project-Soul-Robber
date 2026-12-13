/* Area a80, /GS file 1: item argument table loader (0x85C50). Names inferred. */
#include "a80.h"

/* Per-file views of the loaded table (0x3ED1D4) and its slot array (0x3ED1D0). */
typedef struct A80ArgHdr { uint8_t unk00[8]; int32_t count; uint8_t unk0C[4]; } A80ArgHdr;   /* then count 0x20-byte records */
typedef struct A80ArgSlot { void *rec; int32_t i04; int32_t id08; int32_t i0C; } A80ArgSlot;

extern const char m1_fmtItemArg26F930[];
int   a6b_Printf2(char *buf, const char *fmt, ...);        /* 0x0007E0A0 */
void *sub_00037570(const char *path, int align);          /* load a whole file */
void *sub_00053820(int pool, int size, int a, int b);

/* 0x00085C50: load the item argument file for (a, b) and point one slot at
   each of its 0x20-byte records (id -1, rest 0), allocating the slot array
   the first time. The slot walk is based at +8 like the original (volatile
   copy, precedent m3_35). */
void a80_ItemArgLoad085C50(int a, int b)
{
    char path[256];
    A80ArgHdr *h;
    uint8_t *rec;
    uint8_t *q;
    int i;

    a6b_Printf2(path, m1_fmtItemArg26F930, a, b);
    a80_g3ED1D4 = sub_00037570(path, 0x40);
    if (a80_g3ED1D4 == 0)
        return;
    if (a80_g3ED1D0 == 0)
        a80_g3ED1D0 = sub_00053820(3, ((A80ArgHdr *)a80_g3ED1D4)->count << 4, 0, 0);
    h = (A80ArgHdr *)a80_g3ED1D4;
    rec = (uint8_t *)h + sizeof(A80ArgHdr);
    q = (uint8_t *)a80_g3ED1D0 + 8;
    for (i = 0; i < h->count; i++, rec += 0x20, q += sizeof(A80ArgSlot)) {
        uint8_t *volatile vq = q;
        A80ArgSlot *s = (A80ArgSlot *)(vq - 8);
        s->rec = rec;
        s->i04 = 0;
        s->id08 = -1;
        s->i0C = 0;
    }
}
