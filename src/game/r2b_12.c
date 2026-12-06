/* Area r2b, file 12: fire every due event of one track (0x000E2C20, 0x000E2C70, 0x000E2CC0, 0x000E2D10). Names inferred. */
#include <stdint.h>

typedef struct R2bEv12 {       /* track event: time, then its message id */
    uint32_t pos00;
    uint8_t  unk04[4];
    int32_t  id08;             /* +0x08 */
} R2bEv12;

typedef struct R2bSet12 {
    int32_t id00;              /* +0x00 set id (handler table key) */
} R2bSet12;

typedef void (*R2bFire12)(R2bSet12 *s, R2bEv12 *e);

R2bEv12  *r2b_TrackFire(R2bSet12 *s, int track, uint32_t pos, uint32_t base);   /* 0x000E0BD0 */
R2bFire12 sub_000E9BC0(int set, int id);         /* handler for track 1 events */
R2bFire12 sub_000E9C00(int set, int id);         /* tracks 2 and 6 */
R2bFire12 sub_000E9C40(int set, int id);         /* track 5 */

/* Fire every event of track k due at pos through its handler and return
   the last one fired. regargs: s=EDI. The loop only exits on the fire
   call's null; a bottom test on a volatile (the track number, never 0)
   stops cl rotating it and duplicating the fire call. */
#define R2B_FIRE_ALL(name, k, lookup)                       \
R2bEv12 *name(R2bSet12 *s, uint32_t pos)                    \
{                                                           \
    R2bEv12 *e, *last;                                      \
    R2bFire12 fn;                                           \
    volatile int go;                                        \
    last = 0;                                               \
    go = k;                                                 \
    do {                                                    \
        e = r2b_TrackFire(s, k, pos, 0);                    \
        if (e == 0)                                         \
            break;                                          \
        last = e;                                           \
        fn = lookup(s->id00, e->id08);                      \
        if (fn != 0)                                        \
            fn(s, e);                                       \
    } while (go);                                           \
    return last;                                            \
}

/* 0x000E2C20: track 1. */
R2B_FIRE_ALL(r2b_FireTrack1E2C20, 1, sub_000E9BC0)
/* 0x000E2C70: track 2. */
R2B_FIRE_ALL(r2b_FireTrack2E2C70, 2, sub_000E9C00)
/* 0x000E2CC0: track 5. */
R2B_FIRE_ALL(r2b_FireTrack5E2CC0, 5, sub_000E9C40)
/* 0x000E2D10: track 6. */
R2B_FIRE_ALL(r2b_FireTrack6E2D10, 6, sub_000E9C00)
