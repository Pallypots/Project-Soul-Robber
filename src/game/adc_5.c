/* Area adc, file 5: script system reset. Names inferred. */
#include "adc.h"

extern int32_t  adc_scriptBase417860;
extern uint8_t  adc_optsA3EDD40[], adc_optsB3EE6C8[];
extern uint8_t  aec_3EDD20[];
extern int32_t  g_acb_table, aec_3F0744;
void sub_000DDDE0(void);                 /* reset the script variables */
void r2_ResetModesA(void);
void r2_ResetModesB(void);
void a60_FlagsSet(void *t, int bits);
void sub_000DF9C0(void);                 /* stop script sounds */

/* 0x000DF9E0: reset the script system: clear the state words, the script table pointers and
   every one of the 64 threads (no code, no stack, wait 0, flags 0, link -1), reset the script
   variables and both mode sets, rebuild the two option blocks (defaults, attach to their text
   boxes, flag 0x80, layouts 0 and 0x15), and stop the script sounds. */
void adc_ScriptReset(void)
{
    AdcThread *t;
    int i, j;
    af0_var3F0734 = 0;
    af0_var3F0738 = 0;
    af0_var3F073C = 0;
    adc_scriptBase417860 = 0;
    adc_scriptTable = 0;
    adc_threadCount = 0;
    for (i = 0; i < 64; i++) {
        t = &adc_threads[i];
        t->start = 0;
        t->pc = 0;
        t->id = 0;
        t->depth = 0;
        for (j = 0; j < 16; j++)
            t->stack[j] = 0;
        t->wait = 0.0f;
        t->flags = 0;
        t->unk58 = -1;
    }
    sub_000DDDE0();
    r2_ResetModesA();
    sub_00075F00(adc_optsA3EDD40);
    sub_0003FAB0(&af0_var3EE6A8, adc_optsA3EDD40);
    a60_FlagsSet(adc_optsA3EDD40, 0x80);
    sub_00018620(&af0_var3EE6A8, 0);
    r2_ResetModesB();
    g_acb_table = 0;
    aec_3F0744 = 0;
    sub_00075F00(adc_optsB3EE6C8);
    sub_0003FAB0(aec_3EDD20, adc_optsB3EE6C8);
    a60_FlagsSet(adc_optsB3EE6C8, 0x80);
    sub_00018620(aec_3EDD20, 0x15);
    sub_000DF9C0();
}
