/* Area r4: heap block insert (0x001BB2E0), kept apart from its callee 0x001BB0B0. Names inferred. */
#include "r4.h"

/* 0x001BB2E0: take the first unused block record and link it into the
   address-sorted block list for [addr, addr+size) with the access code of
   kind. Returns -1 (record left unused) when it would overlap its previous
   or next block, else 0. Like the original, with no free record the writes
   go through a null pointer. */
int r4_HeapInsert1BB2E0(uint16_t addr, uint16_t size, int kind)
{
    R4Heap *h = r4_g40F75C;
    R4Blk *n = 0, *p;
    uint32_t i;

    for (i = 0; i < h->count; i++)
        if (!r4_g40F760[i].used) {
            n = &r4_g40F760[i];
            break;
        }
    p = h->first;
    if (p == 0) {
        n->prev = 0;
        n->next = 0;
    } else {
        for (;;) {
            if (addr <= p->addr) {
                n->prev = p->prev;
                n->next = p;
                break;
            }
            if (p->next == 0) {
                n->prev = p;
                n->next = 0;
                break;
            }
            p = p->next;
        }
        if (n->prev) {
            int32_t volatile a = addr;   /* keeps the signed int compare */
            if (n->prev->size + n->prev->addr > a)
                return -1;
        }
    }
    if (n->next) {
        int32_t volatile e = n->next->addr;   /* keeps the signed int compare */
        if (addr + size > e)
            return -1;
    }
    n->used = 1;
    n->lock0A = 0;
    n->lock0B = ~r4_HeapKindCode(kind) & 7;
    n->addr = addr;
    n->size = size;
    if (n->prev == 0)
        r4_g40F75C->first = n;
    else
        n->prev->next = n;
    if (n->next)
        n->next->prev = n;
    return 0;
}
