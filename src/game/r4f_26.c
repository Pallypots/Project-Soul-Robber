/* Area r4f: stop a driver voice (r4f_26). Names inferred. */
#include "r4f.h"

extern R4fCueRec r4f_cues33B458[];        /* 0x0033B458 per-sound cue records */
extern uint8_t   r4f_slotTab40E6B8[];     /* 0x0040E6B8 0xB4-byte driver slots, by group - 1 */
extern uint32_t  r4f_stopFlags40EDC4;     /* 0x0040EDC4 bit 0: a voice was stopped */
extern int32_t   r4f_stopVoice40EDC0;     /* 0x0040EDC0 */
extern void     *r4d_drvDev40E690;
int  R4D_FASTCALL sub_001ACF00(void *slot);
void __fastcall m1_PeerCall1AA650(void *slot, int unusedEdx, int a, int b, void *h);   /* thiscall, ECX=slot */

/* 0x001AAD40: stop voice v (counterpart of 0x1AAF10): when it is active,
   note the first stop in flag bit 0 (and which voice); if group grp's
   slot is busy and the voice has a handle (and, except group 10, its cue
   record, an always-true address test kept from the original), release it
   on the device and in the slot, then clear the voice record.
   Stack args (unused grp unused v). */
void r4f_DrvVoiceStop1AAD40(int unused1, int grp, int unused3, int v)
{
    R4fDrvVoice *d = &r4f_voices40CF50[v];
    uint8_t *slot;
    int g;

    if (d->b28 == 0)
        return;
    if (!(d->b28 & (uint8_t)r4f_stopFlags40EDC4)) {
        r4f_stopFlags40EDC4 |= 1;
        r4f_stopVoice40EDC0 = v;
    }
    {
        int32_t volatile vg = grp - 1;   /* keeps group-1 apart from the slot table base */
        g = vg;
    }
    slot = r4f_slotTab40E6B8 + g * 0xB4;
    if (sub_001ACF00(slot) == 0 || r4f_voiceH40E5D8[v] == 0)
        return;
    if (g != 9) {
        R4fCueRec *volatile cue = &r4f_cues33B458[grp];
        if (cue == 0)
            return;
    }
    sub_00222538(r4d_drvDev40E690, &d->w2C);
    sub_002225B2(r4d_drvDev40E690, &d->w2C);
    m1_PeerCall1AA650(slot, 0, -1, 2, r4f_voiceH40E5D8[v]);
    d->id00 = -1;
    d->f24 = -1;
    d->b28 = 0;
    *(volatile uint8_t *)&d->b29 = 0;   /* separate byte store */
    d->b2A = 0;
    d->f30 = 0;
    d->h38 = 0;
    r4f_voiceH40E5D8[v] = 0;
}
