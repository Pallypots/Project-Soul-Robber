/* Area m1, file 543: music layer control for the four-part area theme (0xB40A0). Names inferred. */
#include <stdint.h>

/* Channel-0 controller returned by 0xA4290. */
typedef struct M1Chan543 { uint8_t unk00[0x48]; int32_t mode48; } M1Chan543;

/* Music state: +0x08 bits 0-3 = parts playing, 0x4000/0x8000 = stream started. */
typedef struct M1Mus543 { uint8_t unk00[8]; uint32_t bits08; } M1Mus543;

M1Chan543 *sub_000A4290(int ch);
int  sub_000D9A70(int flag);
void sub_000D9AB0(int flag);
void sub_000D9B30(int flag);
void sub_000A42F0(int ch, int mode);
int  sub_000A4370(int ch);
int  sub_00047BB0(void);
int  sub_00047F20(void);
int  sub_00047F30(void);
void m1_TrackSetPart49180(int t, int part, int vol, float a, int b, int c, float d);
int  sub_0019BE60(int k);
int  sub_00048A00(int id, int k);
int  a80_AnyLowFlags(void);
int  a80_ModeFlag1(void);

/* 0x000B40A0: unless flag 0x2B1 (or 0x128 without 0x12A) is set, builds a four-bit mask
   from flags 0xE7-0xEE (one bit per collected part) and drives channel 0: mode 0 silences
   all parts of stream 0x23, mode 1 starts stream 0x23 and fades each part in or out to
   match the mask, modes 3/5 wait on the channel (setting/clearing flag 0xEF), mode 4 with
   all parts plays the full theme. With flag 0xEF and all four parts it forces mode 4.
   Always returns 1. (regargs: m=EDI) */
int m1_MusicLayersB40A0(M1Mus543 *m)
{
    M1Chan543 *c = sub_000A4290(0);
    uint32_t mask, bit;
    int t, i;

    if (sub_000D9A70(0x2B1)) return 1;
    if (sub_000D9A70(0x128) && !sub_000D9A70(0x12A)) return 1;
    mask = 0;
    if (sub_000D9A70(0xE7) || sub_000D9A70(0xEB)) mask = 1;
    if (sub_000D9A70(0xE8) || sub_000D9A70(0xEC)) mask |= 2;
    if (sub_000D9A70(0xE9) || sub_000D9A70(0xED)) mask |= 4;
    if (sub_000D9A70(0xEA) || sub_000D9A70(0xEE)) mask |= 8;
    if (sub_000D9A70(0xEF) && mask == 0xF && c->mode48 != 4) sub_000A42F0(0, 4);
    switch (c->mode48) {
    case 0:
        if (mask) sub_000A42F0(0, 1);
        if (sub_00047BB0() <= 0) return 1;
        if (sub_00047F20() == 0x23) return 1;
        if (m->bits08 & 0x8000) return 1;
        t = sub_00047F30();
        m1_TrackSetPart49180(t, 0, 0, 1.0f, 0, 1, 2000.0f);
        m1_TrackSetPart49180(t, 1, 0, 1.0f, 0, 1, 2000.0f);
        m1_TrackSetPart49180(t, 2, 0, 1.0f, 0, 1, 2000.0f);
        m1_TrackSetPart49180(t, 3, 0, 1.0f, 0, 1, 2000.0f);
        m->bits08 &= ~0x8000u;
        return 1;
    case 1:
        if (mask == 0) sub_000A42F0(0, 0);
        else if (mask == 0xF) sub_000A42F0(0, 3);
        if (sub_00047F20() != 0x23 && !(m->bits08 & 0x8000) && !sub_0019BE60(1)) {
            sub_00048A00(0x23, 0);
            m->bits08 |= 0x8000;
        }
        if (sub_00047F20() != 0x23) return 1;
        t = sub_00047F30();
        for (i = 0; i < 4; i++) {
            bit = 1u << i;
            if (mask & bit) {
                if (!(m->bits08 & bit)) {
                    m1_TrackSetPart49180(t, i, 0x3FFF, 1.0f, 0, 1, 2000.0f);
                    m->bits08 |= bit;
                }
            } else if (m->bits08 & bit) {
                m1_TrackSetPart49180(t, i, 0, 1.0f, 0, 1, 2000.0f);
                m->bits08 &= ~bit;
            }
        }
        return 1;
    case 3:
        if (!sub_000A4370(0)) return 1;
        sub_000A42F0(0, 4);
        sub_000D9AB0(0xEF);
        return 1;
    case 4:
        if (mask != 0xF) {
            sub_000A42F0(0, 5);
            return 1;
        }
        if (sub_00047F20() != 0x23 && !(m->bits08 & 0x4000)) {
            if (!sub_000D9A70(0x2B0)) return 1;
            if (a80_AnyLowFlags()) return 1;
            if (a80_ModeFlag1()) return 1;
            if (sub_00047F20() != 4) return 1;
            sub_00048A00(0x23, 0);
            m->bits08 |= 0x4000;
            return 1;
        }
        if (sub_00047F20() != 0x23) return 1;
        if (!(m->bits08 & 0x4000)) return 1;
        t = sub_00047F30();
        m1_TrackSetPart49180(t, 0, 0x3FFF, 1.0f, 0, 1, 2000.0f);
        m1_TrackSetPart49180(t, 1, 0x3FFF, 1.0f, 0, 1, 2000.0f);
        m1_TrackSetPart49180(t, 2, 0x3FFF, 1.0f, 0, 1, 2000.0f);
        m1_TrackSetPart49180(t, 3, 0x3FFF, 1.0f, 0, 1, 2000.0f);
        m->bits08 &= ~0x4000u;
        return 1;
    case 5:
        if (!sub_000A4370(0)) return 1;
        sub_000A42F0(0, 0);
        sub_000D9B30(0xEF);
        return 1;
    default:
        sub_000A42F0(0, 0);
        return 1;
    }
}
