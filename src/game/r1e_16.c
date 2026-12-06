/* Area r1e, file 16: sequence tick (0x000331D0). Names inferred. */
#include <stdint.h>
#include <intrin.h>

extern int32_t r1e_seqQC381850[4];   /* 0x00381850 [0] = sequence phase */
extern float   r1e_seqVal38186C;     /* 0x0038186C */
extern float   r1e_timer381870;      /* 0x00381870 */
void r1e_FadeSeqC32DD0(void);
void r1e_SeqFadeC(void);
void r1e_SeqStepC(void);
void sub_000720A0(float *t, int32_t z);

/* 0x000331D0: run the current phase (1-3) of the sequence, then count both
   timers down while they are positive. The __nop() in case 0 is ours: it
   gives case 0 its own block so cl builds the orig's 0..3 jump table (one
   extra nop instruction; the orig's case 0 entry points at the join). */
void sub_000331D0(void)
{
    switch (r1e_seqQC381850[0]) {
    case 0:
        __nop();
        break;
    case 1:
        r1e_FadeSeqC32DD0();
        break;
    case 2:
        r1e_SeqFadeC();
        break;
    case 3:
        r1e_SeqStepC();
        break;
    }
    if (r1e_seqVal38186C > 0.0f)
        sub_000720A0(&r1e_seqVal38186C, 0);
    if (r1e_timer381870 > 0.0f)
        sub_000720A0(&r1e_timer381870, 0);
}
