/* Area r1, group 15: state pool builder 0x0001F210. Names inferred. */
#include "r1.h"

/* A pool of state blocks with a parent list and child chains. */
typedef struct R1StatePool {
    int32_t  count;             /* +0x00 parent states */
    int32_t  arg04;             /* +0x04 */
    R1State *states;            /* +0x08 count blocks of 0x150 bytes */
    int32_t  w0C, w10;          /* +0x0C */
} R1StatePool;

/* 0x0001F210: build a pool of n parent states (ids 0..n-1), each with
   kids child states (ids 0..kids-1) appended to its child chain; the
   pool header, parent array and children come from 0x00053AB0. Calls
   0x0001CEB0 with ESI=state EAX=id (written as an ordinary call). */
R1StatePool *r1_StatePoolNew(int n, int32_t arg, int kids)
{
    R1StatePool *p = (R1StatePool *)sub_00053AB0(0x20, 0, 0x1CE);
    R1State *c, *t;
    int i, j;
    p->count = n;
    p->arg04 = arg;
    p->states = (R1State *)sub_00053AB0(n * 0x150, 0, 0x1D2);
    for (i = 0; i < n; i++) {
        r1_StateReset(&p->states[i], i);
        for (j = 0; j < kids; j++) {
            c = (R1State *)sub_00053AB0(0x150, 0, 0x1EB);
            r1_StateReset(c, j);
            c->parent38 = &p->states[i];
            t = p->states[i].next3C;
            if (t == 0) {
                p->states[i].next3C = c;
            } else {
                while (t->next3C)
                    t = t->next3C;
                t->next3C = c;
            }
        }
    }
    p->w0C = 0;
    p->w10 = 0;
    return p;
}
