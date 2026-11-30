/* Area m1, file 387: controller start-up. Names inferred. */
#include "m1_pad.h"

extern uint8_t m1_padBuf3E0600[2][0x100];
extern uint8_t m1_padCfg2C8690[];
void sub_001A91F0(int a);
void sub_001784D0(int pad, int a, void *cfg);
void m1_PadReset04ED90(int pad);          /* regargs: pad=EDX */
/* Controller driver calls that were compiled out to one shared "return 0" stub (0xAD090);
   each name stands for a different original call. */
int  m1_PadOpenAD090(int pad, int a, void *buf);
int  m1_PadStateAD090(int pad, int a);
int  m1_PadWaitAD090(int a);

/* 0x4EFE0: open both controllers and wait while each reports "busy" (2), load the default
   configuration into each (waiting again), then reset both pads with a stick dead zone of
   40 on every axis. */
int m1_PadInit04EFE0(void) {
    int i;
    sub_001A91F0(0);
    for (i = 0; i < 2; i++) {
        m1_PadOpenAD090(i, 0, m1_padBuf3E0600[i]);
        while (m1_PadStateAD090(i, 0) == 2)
            m1_PadWaitAD090(0);
    }
    for (i = 0; i < 2; i++) {
        sub_001784D0(i, 0, m1_padCfg2C8690);
        while (m1_PadStateAD090(i, 0) == 2)
            m1_PadWaitAD090(0);
    }
    for (i = 0; i < 2; i++) {
        m1_PadReset04ED90(i);
        /* volatile byte stores: our cl would merge the four stores into one dword */
        *(volatile uint8_t *)&m1_pads42CA20[i].deadZone[0] = 40;
        *(volatile uint8_t *)&m1_pads42CA20[i].deadZone[1] = 40;
        *(volatile uint8_t *)&m1_pads42CA20[i].deadZone[2] = 40;
        *(volatile uint8_t *)&m1_pads42CA20[i].deadZone[3] = 40;
    }
    return 0;
}
