/* Area m1, /GS file 27: numbered sub-file key loader (0x0008F430). Names inferred. */
#include <stdint.h>

typedef struct M1KeyOwn27 {
    uint8_t  pad00[0x18];
    uint16_t flags18;           /* bit 1: loaded; bits 2-3 cleared on load */
    uint8_t  pad1A[2];
    int32_t  id1C;              /* packed id: hi nibble, 8-bit group, 12-bit index, low byte */
    uint8_t  pad20;
    int8_t   kind21;
    uint8_t  pad22[3];
    uint8_t  bank25;            /* extends the hi nibble */
    uint8_t  pad26[2];
    void    *tree28;            /* child key list */
} M1KeyOwn27;
typedef struct M1KeySrc27 { int32_t x00; int32_t id04; } M1KeySrc27;

extern const char m1_fmtKey270444[];
int   a8b_KindValue(int kind);
void  a6b_SetHeap(int kind, int heap);
void  a80_PrintId(M1KeySrc27 *o, void *out);
int   sub_0007E0A0(char *out, const char *fmt, ...);
int   a6b_Check374C0(const void *a);
int   r6c_KeyNewFrom(void **out, int v, const void *src);
int   a6b_StoreVia1C(void *o, int v);
void *r6c_TreeAddChild(void *parent, void *c);

/* 0x0008F430: if o (ESI) is not loaded yet, builds "<dir>/..." names with
   a running number n until no such file exists; each existing one is read
   into a key block, tagged with o's id and appended to o's child list.
   Marks o loaded. */
int m1_KeyLoad08F430(M1KeyOwn27 *o, M1KeySrc27 *a)
{
    void *r = 0;
    char name[0x40];
    char dir[0x40];
    int n, hi, grp, idx, lo;
    int32_t id;

    if (!(o->flags18 & 2)) {
    id = o->id1C;
    hi = (int)((uint32_t)id >> 28) + (o->bank25 << 4);
    grp = (id >> 20) & 0xFF;
    idx = (id >> 8) & 0xFFF;
    lo = id & 0xFF;
    a6b_SetHeap(6, a8b_KindValue(o->kind21));
    n = 0;
    a80_PrintId(a, dir);
    sub_0007E0A0(name, m1_fmtKey270444, dir, a->id04, hi, a->id04, hi, grp, idx, lo, 0);
    if (!a6b_Check374C0(name)) {
        do {
            r6c_KeyNewFrom(&r, 0, name);
            a6b_StoreVia1C(r, (int)(((((uint32_t)o->id1C >> 28) + (o->bank25 << 4)) << 24)
                                    | ((uint32_t)o->id1C & 0x0FFFFFFF)));
            o->tree28 = r6c_TreeAddChild(o->tree28, r);
            r = 0;
            n++;
            a80_PrintId(a, dir);
            sub_0007E0A0(name, m1_fmtKey270444, dir, a->id04, hi, a->id04, hi, grp, idx, lo, n);
        } while (!a6b_Check374C0(name));
    }
    o->flags18 = (uint16_t)((o->flags18 & ~0xC) | 2);
    }
    return (int)*(void *volatile *)&r;
}
