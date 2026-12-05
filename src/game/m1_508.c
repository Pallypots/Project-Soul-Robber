/* Area m1, group 508: player button dispatch (0x000CD660). Names inferred. */
#include "oogie.h"

typedef struct M1Pl508 {
    uint8_t  unk000[0xD4];
    int32_t  modeD4;          /* +0x0D4 */
    uint8_t  unk0D8[0x150 - 0xD8];
    uint32_t flags150;        /* +0x150 */
    uint8_t  unk154[0x1BC - 0x154];
    int32_t  i1BC;            /* +0x1BC */
    uint8_t  unk1C0[0x1D0 - 0x1C0];
    int32_t  i1D0;            /* +0x1D0 */
    uint8_t  unk1D4[0x1D8 - 0x1D4];
    int32_t  bearing1D8;      /* +0x1D8 */
} M1Pl508;

extern uint32_t m1_btnA41CD00[10];   /* 0x0041CD00 button binding masks */
extern uint32_t r4e_g42CA38;         /* 0x0042CA38 buttons pressed this frame */
int  sub_000CD300(M1Pl508 *o);       /* regarg EAX */
int  sub_0019BE60(int k);
void sub_000D2440(M1Pl508 *o);
int  sub_000CCB00(M1Pl508 *o);

/* 0x000CD660: classify this frame's buttons for the player. Returns 2 for the
   bearing button (stores the bearing class), 3 for any of four action
   buttons, 1 or -1 for the swap buttons, else the sign of 0xCCB00. */
int m1_PadDispatch0CD660(M1Pl508 *o)
{
    uint32_t pressed = r4e_g42CA38;
    if (!(pressed & m1_btnA41CD00[8]) && !(m1_btnA41CD00[9] & pressed)) {
        if (m1_btnA41CD00[6] & pressed) {
            o->bearing1D8 = sub_000CD300(o);
            return 2;
        }
        if ((m1_btnA41CD00[2] & pressed) || (m1_btnA41CD00[3] & pressed) ||
            (m1_btnA41CD00[4] & pressed) || (m1_btnA41CD00[5] & pressed))
            return 3;
        goto tail;
    }
    if (o->modeD4 == 2 || o->modeD4 == 4 || (o->flags150 & 0x40282006) || sub_0019BE60(0x4101))
        return -1;
    sub_000D2440(o);
    if (!(pressed & m1_btnA41CD00[8])) {
        o->i1BC = 0;
        return 1;
    }
    if (o->i1D0) {
        o->i1BC = 2;
        return 1;
    }
tail:
    return (sub_000CCB00(o) > 0) - 1;
}
