/* Area a1a, file 5: release an object's device resource under the render lock (0x001A64F0). Names inferred. */
#include "a1a.h"

typedef struct A1aRes5 {
    uint8_t unk00[0x54];
    void   *res54;             /* +0x54 device resource */
} A1aRes5;

/* alias of RtlLeaveCriticalSection: keeps the original's two leave calls apart */
OOG_IMPORT void OOG_STDCALL RtlLeaveCriticalSectionB(void *cs);

/* 0x001A64F0: under the render lock, release o's resource and clear it. */
void a1a_ReleaseRes1A64F0(A1aRes5 *o)
{
    RtlEnterCriticalSection(a1a_renderLock);
    if (o->res54 == 0) {
        RtlLeaveCriticalSection(a1a_renderLock);
        return;
    }
    sub_001D5F50(o->res54);
    o->res54 = 0;
    RtlLeaveCriticalSectionB(a1a_renderLock);
}
