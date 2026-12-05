/* Area r2, group 9: keyed entry switch at 0x000E4E90. Names inferred. */
#include "r2.h"

R2KeyEnt *sub_000E0C30(R2KeyTab *t, int kind, int key, int z);

/* 0x000E4E90: look up entry `key` (kind 3) in t. Unless it is the current one, apply its value range to the
   (a, b) channel (with the extra lookup apply when there was no current entry); entries outside the table
   or a missing entry only set the value. Always finish with the key apply. Returns the entry.
   regargs: a=EBX b=EDI */
R2KeyEnt *r2_KeySwitchE4E90(R2KeyTab *t, int key, R2KeyEnt *cur, int a, int b)
{
    R2KeyEnt *e = sub_000E0C30(t, 3, key, 0);
    int i, v;
    int32_t *p;
    if (e != 0) {
        if (e == cur)
            goto tail;
        p = &e->end20;
        if (p == 0 || (uint8_t *)p >= t->base54 + t->stride50 * t->count4C)
            goto outside;
        if (cur == 0) {
            v = e->val04;
            i = sub_000ED0C0(a, b);
            if (i >= 0)
                sub_000ED1B0(i, v, 0);
            r2_LookupApply(a, b, key);
        }
        r2_LookupApplyN(a, b, e->end20 - e->start00, e->arg24);
        goto tail;
    outside:
        v = e->val04;
        i = sub_000ED0C0(a, b);
        if (i < 0)
            goto tail;
        goto set;
    }
    i = sub_000ED0C0(a, b);
    if (i < 0)
        goto tail;
    v = 0;
set:
    sub_000ED1B0(i, v, 0);
tail:
    i = sub_000ED0C0(a, b);
    if (i >= 0)
        sub_000ECC50(i, key);
    return e;
}
