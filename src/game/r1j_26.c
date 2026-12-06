/* Area r1j: combo sequence tick (0x0002C300). Names inferred. */
#include <stdint.h>
#include <intrin.h>

extern int32_t  r1j_cmdQueue37EECC;    /* 0x0037EECC command phase */
extern uint32_t r1j_seqFlags37EDEC;    /* 0x0037EDEC */
extern int32_t  r1j_seqState37EDF0;    /* 0x0037EDF0 */
void r1j_ComboStep(void);
void sub_0002AE60(void);
void sub_0002AF80(void);
void sub_0002A950(void);
void sub_0002ABD0(void);
void sub_00023B70(void);

/* 0x0002C300: run the command phase (0 clears flag bit 0, 1-3 step it), then
   the sequence state's handler (1-3). The __nop() in the second switch's
   case 0 is ours: it gives case 0 its own block so cl builds the orig's 0..3
   jump table (one extra nop; the orig's case 0 entry points at the return). */
void sub_0002C300(void)
{
    switch (r1j_cmdQueue37EECC) {
    case 0:
        r1j_seqFlags37EDEC &= ~1u;
        break;
    case 1:
        r1j_ComboStep();
        break;
    case 2:
        sub_0002AE60();
        break;
    case 3:
        sub_0002AF80();
        break;
    }
    switch (r1j_seqState37EDF0) {
    case 0:
        __nop();
        break;
    case 1:
        sub_0002A950();
        break;
    case 2:
        sub_0002ABD0();
        break;
    case 3:
        sub_00023B70();
        break;
    }
}
