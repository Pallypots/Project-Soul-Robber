/* Area adc, file 7: start every script thread (0x000DFED0). Names inferred. */
#include <stddef.h>
#include "adc.h"

/* Thread whose pc field is at byte pointer pc. */
#define TH_AT(at) ((AdcThread *)((uint8_t *)(at) - offsetof(AdcThread, pc)))

/* 0x000DFED0: one thread per entry of the script table (self-relative
   offsets, each relative to its own entry, ended by -1): start and pc at the script, id from its first
   16-bit word (read byte-wise), pc past it, wait 0, flags 0, unk58 -1;
   then store the thread count. Like the original, the walk pointer sits
   at the pc field and is bumped to the next thread before the trailing
   stores; reading it once per step through a volatile view keeps those
   offsets. Also known as sub_000DFED0. */
void adc_ThreadsStart0DFED0(void)
{
    int32_t *t;
    uint8_t *pe, *pb;
    uint8_t *d;
    union { uint16_t w; struct { uint8_t lo, hi; } b; } v;   /* built byte-wise (bh/bl) */
    int i;

    t = adc_scriptTable;
    i = 0;
    if (t != 0 && t[0] != -1) {
        pe = (uint8_t *)&adc_threads[0].pc;
        do {
            pb = *(uint8_t *volatile *)&pe;
            d = (uint8_t *)&t[i] + t[i];
            TH_AT(pb)->pc = d;
            TH_AT(pb)->start = d;
            v.w = 0;
            v.b.hi = d[1];
            d += 2;
            i++;
            pe = pb + sizeof(AdcThread);
            pb = *(uint8_t *volatile *)&pe;
            v.b.lo = (*(uint8_t *volatile *)&d)[-2];
            TH_AT(pb - sizeof(AdcThread))->pc = d;
            TH_AT(pb - sizeof(AdcThread))->wait = 0.0f;
            TH_AT(pb - sizeof(AdcThread))->flags = 0;
            TH_AT(pb - sizeof(AdcThread))->unk58 = -1;
            TH_AT(pb - sizeof(AdcThread))->id = (int16_t)v.w;
        } while (t[*(volatile int *)&i] != -1);
    }
    adc_threadCount = i;
}
