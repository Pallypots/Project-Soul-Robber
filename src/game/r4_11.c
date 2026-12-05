/* Area r4: track-list dispatcher at 0x001B1D40 (r4_11). Names inferred. */
#include "r4.h"

typedef struct R4Track {      /* 0x34-byte records, list ends with type 0 */
    int32_t type;             /* +0x00: 1, 2 or 3 */
    uint8_t unk04[0x34 - 0x04];
} R4Track;
typedef struct R4TrackHost {
    uint8_t  unk00[0xB4];
    R4Track *tracks;          /* +0xB4 */
} R4TrackHost;

extern int r4_trackBusy;      /* 0x0040F1B4 */
int r4_TrackType1(R4TrackHost *h, R4Track *t, int v);   /* 0x001B1730 regargs h=EAX t=ESI v=EDI */
int r4_TrackType2(R4TrackHost *h, R4Track *t);          /* 0x001B1850 regargs h=EAX t=ECX */
int r4_TrackType3(R4TrackHost *h, R4Track *t);          /* 0x001B1AF0 regargs h=EAX t=ECX */

/* 0x001B1D40: run every track of h; each handler may replace v, which is returned. */
int r4_TrackRun(int v, R4TrackHost *h)
{
    R4Track *t;
    if (r4_trackBusy != 0)
        return v;
    t = h->tracks;
    if (t == 0)
        return v;
    for (; t->type != 0; t++) {
        switch (t->type) {
        case 1: v = r4_TrackType1(h, t, v); break;
        case 2: v = r4_TrackType2(h, t); break;
        case 3: v = r4_TrackType3(h, t); break;
        }
    }
    return v;
}
