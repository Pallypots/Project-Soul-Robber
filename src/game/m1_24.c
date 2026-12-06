/* Area m1, file 24: channel table sweeps (10 x 0x48 at 0x0042CB20). Names inferred. */
#include <stdint.h>

typedef struct M1Chan48 {
    uint8_t unk00[0x20];
    int32_t kind20;            /* +0x20, 0 ends the table */
    int32_t handle24;          /* +0x24 */
    uint8_t unk28[0x44 - 0x28];
    uint32_t flags44;          /* +0x44 bit 0 = paused */

} M1Chan48;
extern M1Chan48 m1_chans42CB20[10];  /* 0x0042CB20 */
void sub_00037830(M1Chan48 *c);          /* regargs: c=EAX */

/* 0x00037AF0: updates every active kind-1 channel (stops at the first empty one). */
void m1_ChanUpdate37AF0(void)
{
    int i;
    M1Chan48 *c = m1_chans42CB20;
    for (i = 0; i < 10; i++, c++) {
        if (c->kind20 == 0)
            return;
        if (!(c->flags44 & 1) && c->kind20 == 1)
            sub_00037830(c);
    }
}


void sub_00037910(M1Chan48 *c, int a);   /* regargs: c=ESI */
void sub_00037790(M1Chan48 *c, int a);   /* regargs: c=ESI */

/* 0x00037B20: passes a to every active channel: kind 1 -> 0x37910, kind 2 -> 0x37790. */
void m1_ChanApply37B20(int a)
{
    int i;
    M1Chan48 *c = m1_chans42CB20;
    for (i = 0; i < 10; i++, c++) {
        if (c->kind20 == 0)
            return;
        if (!(c->flags44 & 1)) {
            switch (c->kind20) {
            case 1:
                sub_00037910(c, a);
                break;
            case 2:
                sub_00037790(c, a);
                break;
            }
        }
    }
}

M1Chan48 *sub_00037780(void);
void sub_001B9650(int h);
void sub_001B9FC0(int h);
void sub_00037AE0(void);
extern uint8_t *m1_chanG3DA2D8[5];  /* 0x003DA2D8 per-slot pad state (0x40-byte entries from +4) */

/* 0x00037BC0: stops every kind-1 channel's handle and unpauses it, clears the five
 * channel globals, runs 0x37AE0 and clears them again. */
void m1_ChanShutdown37BC0(void)
{
    M1Chan48 *c = sub_00037780();
    int i;
    for (i = 10; i != 0; i--, c++) {
        if (c->kind20 == 1) {
            if (c->handle24 > -1) {
                sub_001B9650(c->handle24);
                sub_001B9FC0(c->handle24);
            }
            c->flags44 &= ~1u;
        }
    }
    for (i = 0; i < 5; i++) {
        if (m1_chanG3DA2D8[i] != 0)
            m1_chanG3DA2D8[i] = 0;
    }
    sub_00037AE0();
    for (i = 0; i < 5; i++)
        m1_chanG3DA2D8[i] = 0;
}

/* one step of the unrolled pass in 0x00037DD0: copy pad entry n's byte to
   kind-1 channel k's pause bit (clear byte: paused) */
#define CHAN_PAD(k)                                     \
    if (c[k].kind20 == 1) {                             \
        if (*pad == 0)                                  \
            c[k].flags44 |= 1;                          \
        else                                            \
            c[k].flags44 &= ~1u;                        \
        n++;                                            \
        pad += 0x40;                                    \
        if (n >= 4)                                     \
            return;                                     \
    }

/* 0x00037DD0: pause the first four kind-1 channels, then if slot 4 has pad
   state, set each one's pause bit from its pad entry. The original compiler
   unrolled the second loop five times; it is written that way here. */
void m1_ChanPadPause37DD0(void)
{
    M1Chan48 *c;
    uint8_t *pad;
    int i, n;
    c = sub_00037780();
    n = 0;
    for (i = 0; i < 10; i++, c++) {
        if (c->kind20 == 1) {
            c->flags44 |= 1;
            if (++n >= 4)
                break;
        }
    }
    pad = m1_chanG3DA2D8[4];
    if (pad == 0)
        return;
    c = sub_00037780();
    pad += 4;
    n = 0;
    for (i = 0; i < 10; i += 5, c += 5) {
        CHAN_PAD(0)
        CHAN_PAD(1)
        CHAN_PAD(2)
        CHAN_PAD(3)
        CHAN_PAD(4)
    }
}

typedef struct M1PadUser24 {
    uint8_t unk000[0x278];
    int32_t slot278;           /* +0x278 pad state slot (0..4) */
    int32_t base27C;           /* +0x27C byte offset into that slot's state */
} M1PadUser24;

#define CHAN_PADU(k)                                    \
    if (c[k].kind20 == 1) {                             \
        if (pad[u->base27C + off + 4] == 0)             \
            c[k].flags44 |= 1;                          \
        else                                            \
            c[k].flags44 &= ~1u;                        \
        off += 0x40;                                    \
        if (off >= 0x100)                               \
            return;                                     \
    }

/* 0x00037C70: unpause the first four kind-1 channels, then if u's pad slot
   has state, set each one's pause bit from the entries at u's offset.
   regargs: u=EDI. Second loop unrolled five times as in the original. */
void m1_ChanPadSync37C70(M1PadUser24 *u)
{
    M1Chan48 *c;
    uint8_t *pad;
    int i, n, off;
    c = sub_00037780();
    n = 0;
    for (i = 0; i < 10; i++, c++) {
        if (c->kind20 == 1) {
            c->flags44 &= ~1u;
            if (++n >= 4)
                break;
        }
    }
    pad = m1_chanG3DA2D8[u->slot278];
    if (pad == 0)
        return;
    c = sub_00037780();
    off = 0;
    for (i = 0; i < 10; i += 5, c += 5) {
        CHAN_PADU(0)
        CHAN_PADU(1)
        CHAN_PADU(2)
        CHAN_PADU(3)
        CHAN_PADU(4)
    }
}
