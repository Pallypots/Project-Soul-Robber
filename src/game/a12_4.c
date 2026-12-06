/* Area a12, file 4: HUD reset (0x00023C00). Names inferred. */
#include <stdint.h>

#define I32(p, o) (*(int32_t *)((uint8_t *)(p) + (o)))

extern uint8_t  m1_stats41FEC0[];                /* 0x0041FEC0 player stats */
extern int32_t  r1i_life37C570;                  /* 0x0037C570 */
extern int32_t  r1i_lifeMax37C574;               /* 0x0037C574 */
extern int32_t  r1i_lifeAdd37C578;               /* 0x0037C578 */
extern int32_t  r1i_popLeft37C57C;               /* 0x0037C57C */
extern uint16_t a12_w37C580;                     /* 0x0037C580 */
extern uint16_t r1i_popOn37C582;                 /* 0x0037C582 */
extern uint16_t r1g_comboReset37EEC4;            /* 0x0037EEC4 */
extern uint16_t r1g_combo37EEBE;                 /* 0x0037EEBE */
extern uint16_t r1g_comboShown37EEC2;            /* 0x0037EEC2 */
extern uint16_t r1g_comboRank37EEBC;             /* 0x0037EEBC */
extern uint16_t r1g_comboRankShown37EEC0;        /* 0x0037EEC0 */
extern int32_t  r1j_g37EE18;                     /* 0x0037EE18 */
extern int32_t  r1i_soulSt37D434[8];             /* 0x0037D434 soul widget queue */
extern uint32_t r1f_seqA37C540, r1f_seqB37D430, r1f_flags37DAA0, r1f_seqD37DC24;
extern uint32_t r1f_seqE37DCF8, r1f_seqF37ED00, r1f_seqG37E090, r1f_seqH37EDEC;
extern uint32_t r1f_seqI37F480, a12_flags37F550, a12_flags37F7F4, r1f_seqJ37FB3C;
int Stats_Get(void *s, int k);                   /* 0x000CF790 */

/* 0x00023C00: reload life and its maximum, clear the pop-up and combo
   counters, empty the eight-entry state queue of each of the 13 HUD
   widgets and clear bit 0 (active) of each widget's flags. The queues lie
   in separate widgets; the original walks them all with one pointer into
   the soul widget's queue (offsets below are from it), which a volatile
   walk pointer keeps (cl would rebase it). */
void a12_HudReset23C00(void)
{
    int32_t *volatile w;
    int32_t *p;
    r1i_life37C570 = Stats_Get(m1_stats41FEC0, 0);
    r1i_lifeMax37C574 = Stats_Get(m1_stats41FEC0, 1);
    r1i_lifeAdd37C578 = 0;
    a12_w37C580 = 0;
    r1i_popOn37C582 = 0;
    r1i_popLeft37C57C = 0;
    r1g_comboReset37EEC4 = 0;
    r1g_combo37EEBE = 0;
    r1g_comboShown37EEC2 = 0;
    r1g_comboRank37EEBC = 0;
    r1g_comboRankShown37EEC0 = 0;
    r1j_g37EE18 = 0;
    for (w = r1i_soulSt37D434; (intptr_t)w < (intptr_t)&r1i_soulSt37D434[8]; w++) {
        p = w;
        I32(p, -0xEF0) = 0;             /* life queue 0x0037C544 */
        I32(p, 0) = 0;                  /* soul queue 0x0037D434 */
        I32(p, 0x670) = 0;              /* item queue 0x0037DAA4 */
        I32(p, 0x7F4) = 0;              /* 0x0037DC28 */
        I32(p, 0x8C8) = 0;              /* 0x0037DCFC */
        I32(p, 0x18D0) = 0;             /* 0x0037ED04 */
        I32(p, 0xC60) = 0;              /* 0x0037E094 */
        I32(p, 0x1A98) = 0;             /* 0x0037EECC */
        I32(p, 0x19BC) = 0;             /* 0x0037EDF0 */
        I32(p, 0x2050) = 0;             /* key queue 0x0037F484 */
        I32(p, 0x2120) = 0;             /* 0x0037F554 */
        I32(p, 0x23C4) = 0;             /* 0x0037F7F8 */
        I32(p, 0x270C) = 0;             /* 0x0037FB40 */
    }
    r1f_seqA37C540 &= ~1u;
    r1f_seqB37D430 &= ~1u;
    r1f_flags37DAA0 &= ~1u;
    r1f_seqD37DC24 &= ~1u;
    r1f_seqE37DCF8 &= ~1u;
    r1f_seqF37ED00 &= ~1u;
    r1f_seqG37E090 &= ~1u;
    r1f_seqH37EDEC &= ~1u;
    r1f_seqI37F480 &= ~1u;
    a12_flags37F550 &= ~1u;
    a12_flags37F7F4 &= ~1u;
    r1f_seqJ37FB3C &= ~1u;
}
