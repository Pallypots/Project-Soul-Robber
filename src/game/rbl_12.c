/* Area rbl, file 12: boss message handler (0x0017A350). Names inferred. */
#include "rbl.h"

/* Per-file views. */
typedef struct RblMExt {
    uint32_t flags00;           /* 0x10 busy, 8 guard ready */
    uint8_t  unk04[0x18 - 4];
    float    wait18;            /* +0x18 */
    uint8_t  unk1C[4];
    float    flash20;           /* +0x20 */
} RblMExt;
typedef struct RblMAct { uint8_t unk000[0x278]; RblMExt *ext278; } RblMAct;
typedef struct RblMMsg { int32_t kind00; int32_t level04; } RblMMsg;

void sub_000414A0(int a);

/* 0x0017A350: reaction of the boss to message m. Busy (flag 0x10): 0.
   Hits 1/2/3/5 (and 14/34/35, which answer -1) use up the guard (flag 8)
   and go to state 2, or just flash when it is not ready; 29/36 flash;
   30..32 go to state 3 with a wait of (level+1)*0x47 frames; 33 answers -1.
   Returns 0 or -1. */
int rbl_BossMsg17A350(void *self, RblMAct *a, RblMMsg *m)
{
    RblMExt *e = a->ext278;
    volatile int st = -1;       /* keeps the original's st >= 0 test */
    int ret = 0;

    if (e->flags00 & 0x10)
        return 0;
    switch (m->kind00) {
    case 14: case 34: case 35:
        ret = -1;
        /* fall through */
    case 1: case 2: case 3: case 5:
        if (!(e->flags00 & 8)) {
            e->flash20 = 2.0f;
            return ret;
        }
        e->flags00 &= ~8;
        st = 2;
        break;
    case 29: case 36:
        e->flash20 = 2.0f;
        return ret;
    case 30: case 31: case 32:
        st = 3;
        sub_000414A0(1);
        e->wait18 = (float)((m->level04 + 1) * 0x47) * a50_frameSeconds;
        ret = -1;
        break;
    case 33:
        ret = -1;
        break;
    default:
        return ret;
    }
    if (st >= 0)
        r3_SetStateD(self, a, st);
    return ret;
}
