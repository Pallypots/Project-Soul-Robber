/* Area r6c, file 15: ending scene loop (0x000791A0). Names inferred. */
#include <stdint.h>
#include <intrin.h>

typedef struct R6cHook15 { int32_t id; void (*fn)(void); } R6cHook15;
extern int32_t    a60_v3E7508;         /* 0x003E7508 scene state (2 = done) */
extern int32_t    a60_v3E750C;         /* 0x003E750C */
extern uint8_t    r6c_obj3E73A0[];     /* 0x003E73A0 */
extern R6cHook15 *r6c_hooks3E74B0;     /* 0x003E74B0 */
extern int32_t    r6c_hookIdx3E74B4;   /* 0x003E74B4 */
void sub_00078270(void);
void sub_00078F50(void);
void r6d_EndingStep(void);
void sub_00053CA0(int32_t n);
int  r1g_KeySeqUpdate(void *o, int32_t z);
void sub_0001AE90(void *o);
void r1c_JobYield(void);
void sub_001A8A70(int32_t z);
void sub_001A0D70(void);
void r1c_JobFinish(void);

/* 0x000791A0: until the scene state reaches 2 run its step (0, 1, 4), then
   0x53CA0(1); in state 0 at substate 0x11 feed the key sequence and run the
   current hook when it ends, else update the object; yield each frame. Then
   0x1A8A70(0), 0x1A0D70 and finish the job. The __nop() in case 5 is ours:
   it gives cl a fourth case so it builds the orig's 0..5 jump table (one
   extra nop; the orig's entries 2, 3 and 5 point at the join). */
void sub_000791A0(void)
{
    void (*fn)(void);

    while (a60_v3E7508 != 2) {
        switch (a60_v3E7508) {
        case 0:
            sub_00078270();
            break;
        case 1:
            sub_00078F50();
            break;
        case 4:
            r6d_EndingStep();
            break;
        case 5:
            __nop();
            break;
        }
        sub_00053CA0(1);
        if (a60_v3E7508 == 0 && a60_v3E750C == 0x11) {
            if (r1g_KeySeqUpdate(r6c_obj3E73A0, 0) != -1 && r6c_hooks3E74B0 != 0
                && (fn = r6c_hooks3E74B0[r6c_hookIdx3E74B4].fn) != 0)
                fn();
        } else {
            sub_0001AE90(r6c_obj3E73A0);
        }
        r1c_JobYield();
    }
    sub_001A8A70(0);
    sub_001A0D70();
    r1c_JobFinish();
}
