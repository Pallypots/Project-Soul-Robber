/* Area r1b, /GS file 1: attach a named record to a link (0x0001DF10). Names inferred. */
#include <stdint.h>
#include "r1b.h"

/* the (name, index) argument: an 8-character name and an item index */
typedef struct R1bLinkArg1 { char name[8]; int32_t index08; } R1bLinkArg1;
typedef struct R1bLinkItem1 { int32_t kind00; uint8_t unk04[4]; struct R1bLinkItem1 *next08; } R1bLinkItem1;
typedef struct R1bLinkDst1 { uint8_t unk00[0x10]; R1bRec *rec10; int32_t index14; } R1bLinkDst1;
typedef struct R1bLink1 {
    uint8_t      unk00[0x20];
    R1bRec      *root20;         /* +0x20 */
    void        *item24;         /* +0x24 */
    R1bLinkDst1 *dst28;          /* +0x28 */
} R1bLink1;

void   sub_001C7DB0(char *d, const char *s, int n);             /* strncpy */
int    r1b_RecNameIs(R1bRec *r, const char *name);
R1bRec *r1b_RecFindName(R1bRec *root, const char *name);
void *__fastcall sub_0001DAA0(int index, void *table);

/* 0x0001DF10: find the record named a->name (the root itself or one below
   it). With a destination set, store the record and index there; otherwise,
   unless the record carries a kind-1 item, look up item a->index08 in its
   part table and keep it in l->item24. Always returns 0xC. */
int sub_0001DF10(int unused, R1bLinkArg1 *a, R1bLink1 *l)
{
    char name[12];
    R1bRec *r;
    R1bLinkItem1 *it;
    void *p;
    int idx;
    volatile int ret;

    sub_001C7DB0(name, a->name, 8);
    idx = a->index08;
    name[8] = 0;
    if (r1b_RecNameIs(l->root20, name))
        r = l->root20;
    else
        r = r1b_RecFindName(l->root20, name);
    if (!l->dst28) {
        if (!r)
            goto out;
        for (it = (R1bLinkItem1 *)r->items; it; it = it->next08)
            if (it->kind00 == 1)
                goto out;
        p = r->part20;
        if (p)
            p = sub_0001DAA0(idx, p);
        l->item24 = p;
        ret = 0xC;
        return ret;
    }
    l->dst28->rec10 = r;
    l->dst28->index14 = idx;
out:
    return 0xC;
}
