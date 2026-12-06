/* Area a9c, file 6: per-frame update of the 45 voice slots at 0x00401D70 (0x0019A6F0). Names inferred. */
#include "a9c.h"

void  sub_001AB850(void);                 /* thread yield */
void  sub_001AA1E0(void *lock);           /* enter */
void  sub_001AA1F0(void *lock);           /* leave */
int   r4f_DrvVoiceBusy(int i);            /* 0x001AB150 */
void  r4f_DrvVoicePoll(int i);            /* 0x001AAE20 */
void  r4f_DrvVoiceTick(void);             /* 0x001AC080 */
extern void *r4c_g402778;                 /* voice lock */

/* 0x0019A6F0: for every slot in use, free it when it is no longer live or its
   driver voice has stopped in state 0/-1 (also clearing the owning link's
   flag); then a slot with +4 set either finishes (state 2) or is polled. Ends
   with the driver tick. The liveness test is the inlined slot getter whose
   bounds check the original turned into a signed pointer range test on
   &slot.linkC; a volatile pointer keeps it. */
void a9c_VoiceUpdate19A6F0(void)
{
    a9c_Slot38 *s;
    a9c_Link24 *l;
    int32_t *volatile sp;
    int i;
    volatile int v;         /* keeps the link offset as (k * 3) << 3 */

    sub_001AB850();
    for (i = 0; i < 45; i++) {
        s = &a9c_g401D70[i];
        if (!s->f0)
            continue;
        sp = &s->linkC;
        if (!((intptr_t)sp >= (intptr_t)&a9c_g401D70[0].linkC && (intptr_t)sp < (intptr_t)&a9c_g401D70[45].linkC
              && s->f0 && s->f10 >= 0)
            || (!sub_001AB0A0(i) && (s->f10 == 0 || s->f10 == -1))) {
            sub_001AA1E0(r4c_g402778);
            v = s->linkC * 3;
            v = v << 3;
            l = (a9c_Link24 *)((uint8_t *)a9c_g3316A0 + v);
            if (l->b10 == i)
                l->b0 = 0;
            s->f0 = 0;
            s->f4 = 0;
            s->f10 = -1;
            s->f14 = -1;
            s->f34 = 0;
            sub_001AA1F0(r4c_g402778);
        }
        if (s->f4) {
            if (!r4f_DrvVoiceBusy(i)) {
                sub_001AA1E0(r4c_g402778);
                s->f4 = 0;
                s->f10 = 2;
                sub_001AA1F0(r4c_g402778);
            } else
                r4f_DrvVoicePoll(i);
        }
    }
    r4f_DrvVoiceTick();
}
