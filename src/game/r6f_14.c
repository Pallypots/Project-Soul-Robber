/* Area r6f, file 14: task list visit (0x0008B7C0). Names inferred. */
#include "r6f.h"

/* 0x0008B7C0: walk the task list at *list, popping each node and calling its
   descriptor's visit handler; stops at the first nonzero result (or -1 for a
   node with no work block). The last node is unlinked; on a stop the rest of
   the list is freed and *list cleared. */
int r6f_TaskListVisit(void *x, R6fTask **list, int arg)
{
    R6fTask *cur;
    R6fDesc *d;
    int (*fn)(void *x, R6fTask **t, int arg);
    int r;
    volatile int rv;

    r = 0;
    if (*list == 0)
        return 0;
    do {
        cur = *list;
        *list = (R6fTask *)sub_0007F300(cur);
        if (cur->work == 0) {
            r = -1;
        } else {
            d = sub_0008AF80(cur->work->kind04, cur->work->sub05);
            fn = d->visit;
            if (fn != 0)
                r = fn(x, &cur, arg);
        }
    } while (r == 0 && *list != 0);
    rv = r;
    sub_0008B760(cur);
    if (rv != 0) {
        sub_0008B400(*list);
        *list = 0;
    }
    return rv;
}
