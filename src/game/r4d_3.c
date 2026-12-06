/* Area r4d: semaphore slot table around 0x001AA1A0-0x001AA51E (r4d_3). Names inferred. */
#include "r4d.h"

/* 0x001AA1A0: allocate a 0x1C-byte physical block and hand it to kernel thunk slot 2. No inputs. */
void *r4d_AllocPersist(void)
{
    void *p = sub_001BD517(0x1C, -1, 0, 4);
    if (!p)
        return 0;
    r4d_Kernel25F8E8(p);
    return p;
}

static int r4d_semFindFree(void)
{
    int i;
    for (i = 0; i < 64; i++)
        if (!r4d_sems40C058[i].open1C)
            return i;
    return -1;
}

static R4dSem *r4d_semGet(int i)
{
    if (i >= 0 && i < 64)
        return &r4d_sems40C058[i];
    return 0;
}

/* 0x001AA240: create a semaphore in a free slot; returns the slot or -1. Stack arg (d). */
int r4d_SemCreate(const R4dSemDesc *d)
{
    R4dSem *s;
    void *h;
    int i;
    sub_001BD1CC(r4d_semLock40C858, (uint32_t)-1);
    i = r4d_semFindFree();
    if (i < 0) {
        sub_001BCFF2(r4d_semLock40C858);
        return -1;
    }
    s = r4d_semGet(i);
    h = sub_001BCF19(0, d->init, d->max, 0);
    if (!h) {
        sub_001BCFF2(r4d_semLock40C858);
        return -1;
    }
    s->h = h;
    s->open1C = 1;
    s->info.count = d->init;
    s->info.max = d->max;
    s->info.init = d->init;
    s->info.waiters = 0;
    s->info.f10 = d->f10;
    s->info.f14 = d->f14;
    sub_001BCFF2(r4d_semLock40C858);
    return i;
}

/* 0x001AA310: delete a slot's semaphore under the table lock. A semaphore still held is first released
   (its count bumped for each release) so waiters wake. Returns the slot, or -1 if it is bad or CloseHandle
   fails. Stack arg (i). */
int OOG_STDCALL sub_001BCFF2b(void *h);   /* ReleaseMutex again (alias stops cl merging the two failure exits) */

int r4d_SemDelete(int i)
{
    R4dSem *s;
    void *h;
    int prev;
    sub_001BD1CC(r4d_semLock40C858, (uint32_t)-1);
    s = r4d_semGet(i);
    if (!s || !(h = s->h)) {
        sub_001BCFF2(r4d_semLock40C858);
        return -1;
    }
    if (sub_001BD1CC(h, 0) == 0x102) {
        s->info.count++;
        sub_001BCF74(h, 1, &prev);
        if (prev > 1) {
            s->info.count += prev;
            sub_001BCF74(h, prev, 0);
        }
    }
    if (!sub_001BC6FD(h)) {
        sub_001BCFF2b(r4d_semLock40C858);
        return -1;
    }
    s->open1C = 0;
    s->h = 0;
    s->info.waiters = 0;
    sub_001BCFF2(r4d_semLock40C858);
    return i;
}

/* 0x001AA3E0: signal a slot's semaphore n times (count capped at max); returns the slot or -1.
   Stack args (i n). */
int r4d_SemSignal(int i, int n)
{
    R4dSem *s = r4d_semGet(i);
    int count, max;
    if (!s || !s->h)
        return -1;
    count = s->info.count;
    max = s->info.max;
    if (count >= max)
        return -1;
    if (s->info.waiters > 0) {
        s->info.waiters -= n;
        if (s->info.waiters < n)
            s->info.waiters = 0;
    }
    s->info.count = count + n;
    if (s->info.count > s->info.max)
        s->info.count = max;
    if (!sub_001BCF74(s->h, n, 0)) {
        sub_001BC741();
        return -1;
    }
    return i;
}

/* 0x001AA460: wait on a slot's semaphore (alertable, retrying on timeout and APC), then take
   one count, yielding while it is negative. Returns the slot or -1. Stack arg (i). */
int r4d_SemWait(int i)
{
    R4dSem *s = r4d_semGet(i);
    uint32_t r;
    if (!s || !s->h)
        return -1;
    s->info.waiters++;
    do {
        r = WaitForSingleObjectEx(s->h, (uint32_t)-1, 1);
    } while (r == 0x102 || r == 0xC0);
    s->info.count--;
    while (s->info.count < 0)
        SwitchToThread();
    return i;
}

/* 0x001AA4D0: copy a slot's counters out; returns the slot or -1. Stack args (i out). */
int r4d_SemGetInfo(int i, R4dSemInfo *out)
{
    R4dSem *s = r4d_semGet(i);
    if (!s || !s->h)
        return -1;
    *out = s->info;
    return i;
}

void *OOG_STDCALL sub_001BCF9A(void *attr, int owned, const char *name);   /* CreateMutex */
extern const char r4d_strXbsema27B6A4[];         /* 0x0027B6A4 "xbsema" */

/* 0x001AA200: clear the 64 semaphore slots and create the table mutex. The
   original walks the slots with a pointer biased to open1C (+0x1C); a
   volatile walk pointer keeps that bias (cl would pick +0x14). */
void r4d_SemInit(void)
{
    int32_t *volatile w;
    int32_t *p;
    for (w = &r4d_sems40C058[0].open1C; (intptr_t)w < (intptr_t)&r4d_sems40C058[64].open1C; w += sizeof(R4dSem) / 4) {
        p = w;
        p[-7] = 0;                      /* h */
        p[0] = 0;                       /* open1C */
        p[-2] = 0;                      /* info.f14 */
        p[-6] = 0;                      /* info +0x00 */
        p[-4] = 0;                      /* info.init */
        p[-5] = 0;                      /* info.max */
        p[-3] = 0;                      /* info.waiters */
        p[-1] = 0;                      /* info +0x18 */
    }
    r4d_semLock40C858 = sub_001BCF9A(0, 0, r4d_strXbsema27B6A4);
}
