/* Area m1, file 535: per-slot scripted scene step (0xB1B30). Names inferred. */
#include <stdint.h>

/* Script state block (3 words). */
typedef struct M1Scene535 {
    uint32_t flags;         /* +0x00 bit 0 = running */
    int32_t  state;         /* +0x04 10..13 steps, 20 = finish */
    int32_t  count;         /* +0x08 frame counter */
} M1Scene535;

extern float a50_framesPerSecond;
extern float m1_frameTime42C858;

int  sub_000D9A70(int flag);                 /* game flag set? */
void sub_000D9AB0(int flag);
void sub_000DFD40(int *a, int *b);
void sub_000A2E10(int ch, int k);
void sub_000A2D40(int ch, int bits);
void sub_000A3620(int ch, int k);
void sub_000A3480(int ch, float v, int k);
void sub_000A43C0(int ch, int k);
void sub_000A4410(int ch, int k);

/* 0x000B1B30: cmd 0 resets, 1 starts at step 10, 3 jumps to the finish (20). Slot 0-5 picks
   the flags (gate, done, done-set) and second channel; step 10 waits for 0xDFD40 to report
   7 and then 6 (14 = finish) and checks the gate and done flags, step 11 waits for the gate
   flag and starts the slot channel, step 12 sets three channels to fade in over a third of a
   second, step 13 (after 3 s) stops them and sets the done flag; step 20 clears and returns 0.
   (regargs: cmd=EAX sc=EDI slot=EBX) */
int m1_SlotSceneB1B30(int cmd, M1Scene535 *sc, int slot)
{
    int gate, done, ch, r1, r2, n;
    volatile int check;

    if (cmd == 0) {
        sc->flags = 0;
        sc->state = 0;
        sc->count = 0;
        return 1;
    }
    if (cmd == 1) {
        sc->flags |= 1;
        sc->state = 10;
        sc->count = 0;
        return 1;
    }
    if (cmd == 3) {
        sc->flags = 0;
        sc->state = 20;
    }
    if (*(volatile int *)&slot == 0)      { ch = 6; done = 0x2BA; gate = 0x73; check = 0x7C; }
    else if (*(volatile int *)&slot == 1) { ch = 7; done = 0x2BB; gate = 0x70; check = 0x7A; }
    else if (*(volatile int *)&slot == 2) { ch = 8; done = 0x2BC; gate = 0x75; check = 0x7E; }
    else if (*(volatile int *)&slot == 3) { ch = 9; done = 0x2BD; gate = 0x71; check = 0x7B; }
    else if (*(volatile int *)&slot == 4) { ch = 0xA; done = 0x2BF; gate = 0x6F; check = 0x79; }
    else if (*(volatile int *)&slot == 5) { ch = 0xB; done = 0x2BE; gate = 0x74; check = 0x7D; }
    n = ++sc->count;
    switch (sc->state) {
    case 10:
        sub_000DFD40(&r1, &r2);
        if (r1 != 7) for (;;) ;
        for (;;) {
            if (r2 == 6) break;
            if (r2 == 14) {
                sc->state = 20;
                return 1;
            }
        }
        if (!sub_000D9A70(check)) {
            sc->state = 20;
            return 1;
        }
        if (!sub_000D9A70(done)) {
            sc->state++;
            return 1;
        }
        sub_000A2E10(slot, 0);
        sc->state = 20;
        return 1;
    case 11:
        if (!sub_000D9A70(gate)) return 1;
        sub_000A4410(slot, 1);
        sub_000A2E10(slot, 0);
        sub_000A3620(slot, 0);
        sc->state++;
        sc->count = 0;
        return 1;
    case 12:
        if (a50_framesPerSecond * 0.0f > (float)n) return 1;
        sub_000A3480(slot, 1.0f, 0);
        sub_000A3480(slot, 1.0f / (a50_framesPerSecond * 3.0f) * m1_frameTime42C858, 1);
        sub_000A3480(slot, 0.0f, 2);
        sub_000A3480(ch, 1.0f, 0);
        sub_000A3480(ch, 1.0f / (a50_framesPerSecond * 3.0f) * m1_frameTime42C858, 1);
        sub_000A3480(ch, 0.0f, 2);
        sub_000A3480(0xE, 1.0f, 0);
        sub_000A3480(0xE, 1.0f / (a50_framesPerSecond * 3.0f) * m1_frameTime42C858, 1);
        sub_000A3480(0xE, 0.0f, 2);
        sub_000A43C0(slot, 0x11);
        sub_000A43C0(ch, 0x11);
        sub_000A43C0(0xE, 0x11);
        sc->count = 0;
        sc->state++;
        return 1;
    case 13:
        if (a50_framesPerSecond * 3.0f > (float)n) return 1;
        sub_000A2D40(ch, 0x20);
        sub_000A4410(slot, 0);
        sub_000A4410(ch, 0);
        sub_000A4410(0xE, 0);
        sub_000D9AB0(done);
        sc->state = 20;
        return 1;
    case 20:
        sc->flags = 0;
        sc->state = 0;
        return 0;
    }
    return 1;
}
