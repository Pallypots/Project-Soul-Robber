/* Area a1a, file 8: game-state stack message pump (0x001A0DB0). Names inferred. */
#include <stdint.h>

typedef struct A1aStk8 { int32_t id; int32_t a04, b08, c0C; } A1aStk8;   /* 16-byte stack entry */
typedef void (*A1aStkFn8)(A1aStk8 *e);
typedef struct A1aRec8 {
    int32_t id;                 /* -1 terminates the table */
    A1aStkFn8 enter04;          /* entry pushed */
    A1aStkFn8 leave08;          /* entry popped */
    A1aStkFn8 pause0C;          /* covered by a new entry */
    A1aStkFn8 resume10;         /* uncovered again */
} A1aRec8;
typedef struct A1aMsg8 { uint8_t pad[0x10]; int32_t kind; int32_t id14; int32_t arg18; } A1aMsg8;
typedef struct A1aNode8 { uint8_t pad[0x0C]; A1aMsg8 *msg; } A1aNode8;

extern A1aRec8  a1a_idTable[];
extern A1aStk8  a1a_g404420[];
extern int32_t  a1a_g4044A0, a1a_g4044A4;
extern uint8_t  a1a_jobQueue404410[], a1a_jobQueue4044A8[];

A1aNode8 *sub_0003DC70(void *q);
void      sub_0003D880(void *q, A1aNode8 *n);
A1aRec8  *a1a_FindId(int id);

/* Same search as a1a_FindId (0x001A0C80); the original has it inlined at
   the enter/leave call sites. */
static __forceinline A1aRec8 *a1a_FindIn8(int id)
{
    int i = 0;
    A1aRec8 *r = a1a_idTable;
    if (r->id != -1) {
        while (r->id != id) {
            r++;
            i++;
            if (r->id == -1)
                break;
        }
    }
    return &a1a_idTable[i];
}

/* 0x001A0DB0: handles every queued state message: kind 0 pushes a new
   state (pausing the top one), kind 1 pops the top state (resuming the
   one below), kind 2 replaces the top state. Each message node goes back
   to the free list. Returns 0 if the queue was empty, else 1. */
int a1a_StatePump1A0DB0(void)
{
    A1aNode8 *n;
    A1aMsg8 *m;
    A1aStk8 *e;
    A1aRec8 *r;
    int i;

    n = sub_0003DC70(a1a_jobQueue4044A8);
    if (n == 0)
        return 0;
    do {
        m = n->msg;
        switch (m->kind) {
        case 2:
            i = a1a_g4044A0;
            if (i >= 0) {
                r = a1a_FindId(a1a_g404420[i].id);
                if (r != 0 && r->leave08 != 0) {
                    r->leave08(&a1a_g404420[i]);
                    i = a1a_g4044A0;
                }
            } else {
                i = 0;
                a1a_g4044A0 = 0;
            }
            e = &a1a_g404420[i];
            e->id = -1;
            e->a04 = 0;
            e->b08 = 0;
            e->c0C = 0;
            e->id = m->id14;
            a1a_g4044A4 = m->id14;
            a1a_g404420[i].c0C = m->arg18;
            r = a1a_FindIn8(e->id);
            if (r != 0 && r->enter04 != 0)
                r->enter04(e);
            break;
        case 1:
            i = a1a_g4044A0;
            if (i < 0)
                for (;;) ;
            r = a1a_FindIn8(a1a_g404420[i].id);
            if (r != 0 && r->leave08 != 0) {
                r->leave08(&a1a_g404420[i]);
                i = a1a_g4044A0;
            }
            a1a_g4044A0 = --i;
            if (i < 0)
                break;
            e = &a1a_g404420[i];
            a1a_g4044A4 = e->id;
            r = a1a_FindId(e->id);
            if (r != 0 && r->resume10 != 0) {
                r->resume10(e);
                i = *(volatile int32_t *)&a1a_g4044A0;   /* keeps this call site apart from enter */
            }
            break;
        case 0:
            i = a1a_g4044A0;
            if (i >= 0) {
                r = a1a_FindId(a1a_g404420[i].id);
                if (r != 0 && r->pause0C != 0) {
                    r->pause0C(&a1a_g404420[i]);
                    i = a1a_g4044A0;
                }
            }
            a1a_g4044A0 = ++i;
            e = &a1a_g404420[i];
            e->id = -1;
            e->a04 = 0;
            e->b08 = 0;
            e->c0C = 0;
            e->id = m->id14;
            a1a_g4044A4 = m->id14;
            a1a_g404420[i].c0C = m->arg18;
            r = a1a_FindIn8(e->id);
            if (r != 0 && r->enter04 != 0)
                r->enter04(e);
            break;
        }
        sub_0003D880(a1a_jobQueue404410, n);
        n = sub_0003DC70(a1a_jobQueue4044A8);
    } while (n != 0);
    return 1;
}
