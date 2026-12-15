/* Area r4f, file 30: start or chain a sound cue (0x001AC1D0). Names inferred. */
#include <stdint.h>

typedef struct R4fCue30 {       /* 0x70-byte cue state */
    uint8_t unk00[4];
    int32_t slot04;             /* +0x04 */
    uint8_t unk08[0x24 - 8];
    int32_t next24;             /* +0x24 chained cue */
    uint8_t unk28;
    uint8_t chain29;            /* +0x29 */
    uint8_t busy2A;             /* +0x2A */
    uint8_t unk2B[0x70 - 0x2B];
} R4fCue30;
typedef struct R4fSlot30 { uint8_t unk[0xB4]; } R4fSlot30;
typedef struct R4fDesc30 { uint8_t unk[0x14]; } R4fDesc30;
typedef struct R4fReq30 { int32_t kind; int32_t unk04; int32_t vol; int32_t unk0C; } R4fReq30;

extern R4fCue30  aac_g40CF50[];
extern int32_t   aac_g40E518[];
extern int32_t   r4f_voiceH40E5D8[];
extern R4fSlot30 aac_g40E604[];
extern R4fSlot30 r4f_slots40E6B8[];         /* 0x0040E6B8 = &aac_g40E604[1] */
extern int32_t   m1_sfxMute40E6A4;
extern R4fDesc30 r4f_cues33B458[];

void m1_PeerCall1AA690(R4fSlot30 *s, int h, int a);          /* s=ECX */
int  sub_001ACF00(R4fSlot30 *s);                             /* s=ECX */
void m1_PeerQuery1AA610(R4fSlot30 *s, R4fReq30 *r, int32_t *h);   /* s=ECX */

/* 0x001AC1D0: for cue i, a chained cue hands its voice to the slot of the
   chain (when valid, cue 0..0x2D) and clears the chain; otherwise when
   slot i is ready and has a voice, queries it with kind 4 and the volume
   (0 when muted). */
void r4f_CueStart1AC1D0(int k, int i)
{
    R4fCue30 *c = &aac_g40CF50[i];
    volatile R4fCue30 *q;       /* volatile: keeps the two byte stores apart */
    R4fDesc30 * volatile d;     /* the original tests the cue address for null */
    volatile int vj, vn;        /* keep the signed range test and the n-based slot address */
    R4fSlot30 *s;
    R4fReq30 r;
    int j, h, n;

    if (c->chain29) {
        j = c->next24;
        h = r4f_voiceH40E5D8[j];
        n = c->slot04;
        q = &aac_g40CF50[j];
        vj = j;
        if (h && aac_g40E518[j] && n >= 1 && vj >= 0 && vj <= 0x2D) {
            m1_PeerCall1AA690(&aac_g40E604[n], h, 0);
            q->chain29 = 0;
            q->busy2A = 0;
        }
        return;
    }
    vn = i - 1;
    d = &r4f_cues33B458[k];
    if (vn != 9 && !d)
        return;
    s = &r4f_slots40E6B8[vn];
    if (!sub_001ACF00(s))
        return;
    if (!r4f_voiceH40E5D8[i] || !aac_g40E518[i])
        return;
    r.kind = 4;
    r.unk0C = 0;
    r.vol = ((m1_sfxMute40E6A4 != 1) - 1) & aac_g40E518[i];
    m1_PeerQuery1AA610(s, &r, &r4f_voiceH40E5D8[i]);
}
