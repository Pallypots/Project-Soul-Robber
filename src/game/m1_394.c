/* Area m1, file 394: menu backdrop model set-up. Names inferred. */
#include <stdint.h>
#include "m1_world.h"

extern M1World    *m1_scene42C8E4;
extern int32_t     m1_keyA423FE4;
extern M1ModelRes *m1_resA3ED534;
extern int32_t     m1_idA3ED52C;
extern int32_t     m1_idB3ED530;
extern M1ModelRes *m1_resB3ED538;
/* 0xA4C10 and 0xA49F0 take their argument in ecx; written as ordinary parameters. */
void sub_000A4C10(int arg);
void sub_000A49F0(int arg);

/* 0xA5470: load the backdrop model bank once (bank 2 in mode 12, bank 0x10 otherwise),
   run the matching set-up, then build the backdrop model (kind 2 or 0x20) and attach it
   to the world. Input arg in ecx (passed through to 0xA4C10); written as an ordinary parameter. */
void m1_BackdropSetup0A5470(int arg)
{
    M1ModelRes *m;
    int kind;
    if (m1_keyA423FE4 != 12) {
        if (!m1_resA3ED534) {
            m1_resA3ED534 = sub_0001F210(0x10, 1);
            m1_idA3ED52C = m1_resA3ED534->id;
            sub_0001DA40(m1_resA3ED534);
        }
        sub_000A4C10(arg);
        kind = 0x20;
    } else {
        if (!m1_resA3ED534) {
            m1_resA3ED534 = sub_0001F210(2, 1);
            m1_idA3ED52C = m1_resA3ED534->id;
            sub_0001DA40(m1_resA3ED534);
        }
        sub_000A49F0(0);
        kind = 2;
    }
    m = sub_0001F930(kind, m1_resA3ED534);
    m1_idB3ED530 = m->id;
    m1_resB3ED538 = m;
    sub_0001CFF0(m1_scene42C8E4->modelRoot, m, 0xC);
}
