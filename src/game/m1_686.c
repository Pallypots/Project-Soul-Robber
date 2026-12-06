/* Area m1, file 686: per-frame controller poll (0x0004F0B0). Names inferred. */
#include "m1_pad.h"

typedef struct A30BytePair { uint8_t a, b; } A30BytePair;
extern A30BytePair a30_bytePairs[];          /* 0x003E05F0 rumble levels wanted per pad */
extern uint8_t m1_padCfg2C8690[];
void r4j_PadMergeAll(void);
int  r4d_PadPresent(int pad, int a);
int  r4d_PadCheck(int pad, int a, int what, int d);
void r4d_PadRumble(int pad, int left, int right);
int  m1_PadRead1A9220(int pad, int a, M1PadRaw *out);
int  sub_001784D0();                           /* driver call, varying arguments */
int  sub_000AD090();                           /* compiled-out driver call (returns 0) */
void m1_PadReset04ED90(int pad);               /* regargs: pad=EDX */
int  r1_HoldStep(int i, int a, int b);         /* regargs: i=EAX a=ESI b=EDX */
int  r1_HoldStep2(int i, int a, int b);        /* regargs: i=EAX a=ESI b=EDX */
uint8_t a30_StickDeadZone(uint8_t v, uint8_t dz);  /* regargs: v=AL dz=BL */

/* 0x0004F0B0: poll both controllers. Each pad steps through a connect
   sequence (type check, configuration, start-up) until it is ready (999);
   a ready pad of a usable kind (2 or 6) has its report read: buttons and
   newly pressed buttons, the four stick axes through their dead zones, the
   raw bytes, and the left stick also as d-pad direction bits. The wanted
   rumble levels are then sent. */
int m1_PadPoll04F0B0(void)
{
    int i, r, n, k;
    intptr_t rr;
#define p (&m1_pads42CA20[i])
    uint32_t btn, dirs, old;
    volatile uint8_t lx;    /* kept on the stack in the original; also stops cl turning the direction tests into cmov */
    uint8_t ly;

    r4j_PadMergeAll();
    /* the original's end test is a signed compare of the rumble record address */
    i = 0;
    for (rr = (intptr_t)&m1_padRumble3E0800[0].right; rr < (intptr_t)&m1_padRumble3E0800[2].right;
         rr += sizeof(M1PadRumble), i++) {
        r = r4d_PadPresent(i, 0);
        p->present0C = r;
        p->frame00++;
        if (r == 0)
            p->state04 = 0;
        switch (p->state04) {
        case 0:
            m1_PadReset04ED90(i);
            if (r != 6 && r != 2)
                break;
            n = r4d_PadCheck(i, 0, 1, 0);
            if (n == 0)
                break;
            k = r4d_PadCheck(i, 0, 2, 0);
            if (k > 0)
                n = k;
            p->type08 = n;
            switch (n) {
            case 2: case 5: case 6:
                break;
            case 4:
                p->state04 = 0x32;
                break;
            case 7:
                p->state04 = 0x64;
                break;
            default:
                p->state04 = 999;
                break;
            }
            break;
        case 0x32:
            if (r4d_PadCheck(i, 0, 2, 0) == 0)
                break;
            p->state04++;
            /* fall through */
        case 0x33:
            if (sub_000AD090(i, 0, 1, 3) == 1)
                p->state04++;
            break;
        case 0x34:
            if (sub_000AD090(i, 0) == 1)
                p->state04--;
            if (sub_000AD090(i, 0) == 0)
                p->state04 = 0;
            break;
        case 0x64:
            if (sub_001784D0(i, 0) != 1) {
                p->state04 = 0;
                break;
            }
            if (sub_001784D0(i, 0, -1, 0) == 0)
                p->state04 = 0;
            if (sub_001784D0(i, 0, m1_padCfg2C8690) == 0)
                break;
            p->state04++;
            sub_000AD090(i, 0);
            break;
        case 0x66:
        case 999:
            if (r4d_PadCheck(i, 0, 1, 0) != 7)
                p->state04 = 0;
            if (r == 6 || r == 2) {
                if (m1_PadRead1A9220(i, 0, &m1_padRaw3E080C) != 0)
                    btn = ((m1_padRaw3E080C.btnHi02 << 8) | m1_padRaw3E080C.btnLo03) ^ 0xFFFF;
                else
                    btn = 0;
                old = p->btn14;
                p->btnNew18 = (old ^ btn) & btn;
                p->btn14 = btn;
                r1_HoldStep(i, old, btn);
                p->analog[0] = a30_StickDeadZone(m1_padRaw3E080C.stick04[0], p->deadZone[0]);
                p->analog[1] = a30_StickDeadZone(m1_padRaw3E080C.stick04[1], p->deadZone[1]);
                lx = a30_StickDeadZone(m1_padRaw3E080C.stick04[2], p->deadZone[2]);
                p->analog[2] = lx;
                ly = a30_StickDeadZone(m1_padRaw3E080C.stick04[3], p->deadZone[3]);
                p->analog[4] = m1_padRaw3E080C.rest08[0];
                p->analog[5] = m1_padRaw3E080C.rest08[1];
                p->analog[6] = m1_padRaw3E080C.rest08[2];
                p->analog[7] = m1_padRaw3E080C.rest08[3];
                p->analog[8] = m1_padRaw3E080C.rest08[4];
                p->analog[9] = m1_padRaw3E080C.rest08[5];
                p->analog[10] = m1_padRaw3E080C.rest08[6];
                p->analog[11] = m1_padRaw3E080C.rest08[7];
                p->analog[12] = m1_padRaw3E080C.rest08[8];
                p->analog[13] = m1_padRaw3E080C.rest08[9];
                p->analog[14] = m1_padRaw3E080C.rest08[10];
                p->analog[15] = m1_padRaw3E080C.rest08[11];
                dirs = 0;
                if (lx < 0x20)
                    dirs = 0x8000;
                if (lx > 0xDF)
                    dirs |= 0x2000;
                p->analog[3] = ly;
                if (ly < 0x20)
                    dirs |= 0x1000;
                if (ly > 0xDF)
                    dirs |= 0x4000;
                old = p->dirs28;
                p->dirsNew2C = (dirs ^ old) & dirs;
                p->dirs28 = dirs;
                r1_HoldStep2(i, old, dirs);
            }
            ((M1PadRumble *)(rr - 1))->left = a30_bytePairs[i].a;
            ((M1PadRumble *)(rr - 1))->right = a30_bytePairs[i].b;
            r4d_PadRumble(i, a30_bytePairs[i].a, a30_bytePairs[i].b);
            break;
        case 0x65:
            if (sub_000AD090(i, 0) == 1)
                p->state04--;
            if (sub_000AD090(i, 0) == 0)
                p->state04 = 999;
            break;
        }
    }
    return 0;
#undef p
}
