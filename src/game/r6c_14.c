/* Area r6c, file 14: vector table lookup by id (0x00079910). Names inferred. */
#include <stdint.h>
#include "r6c.h"

void sub_000F5D40(R6cVec4 *d, const R6cVec4 *s);
void sub_000F5D40c(R6cVec4 *d, const R6cVec4 *s);   /* same function; alias stops cl merging the first copy into the last */

/* 0x00079910 (regargs id=EDX d=EDI): copy the vector stored for id into d:
   the row at index id when its id matches, else the row found by scanning up
   to the -1 terminator (the terminator's vector when none matches). */
void r6c_LookupVec(int id, R6cVec4 *d)
{
    R6cVecEnt *e;
    int i;

    e = (R6cVecEnt *)((uint8_t *)r6c_vecTable + id * (int)sizeof(R6cVecEnt));
    if (e->id == id) {
        sub_000F5D40c(d, &e->v);
        return;
    }
    e = r6c_vecTable;
    for (i = 0; e->id > -1; i++, e++) {
        if (e->id == id) {
            sub_000F5D40(d, &r6c_vecTable[i].v);
            break;
        }
    }
    sub_000F5D40(d, &r6c_vecTable[i].v);
}
