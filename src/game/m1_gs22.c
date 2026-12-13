/* Area m1, /GS file 22: world load script step (0x000BA930). Names inferred. */
#include <stdint.h>

typedef struct M1Script22 { uint32_t flags; int32_t step; int32_t ticks; } M1Script22;
extern int32_t m1_worldA41316C, m1_worldB413170;
extern const char m1_fmtWorld2763B0[];
extern int32_t m1_lightTimes428EC0;
void    a6b_Printf2(char *dst, const char *fmt, ...);
int32_t sub_00037550(const char *path, int flags);
void    sub_000A43C0(int who, int anim);
int     r2b_TestBit(int bit);
void    sub_000A44F0(int who, int v);
void    m1_SetOwnedAnimA4560(int who, int anim);
void    sub_000A4610(int who);
void    m1_StopOwnedSoundsA4670(int who);
void    m1_FlagOwnedA4970(int who, int flag);
void    sub_000A42F0(int who, int mode);

/* 0x000BA930: run the world load script s: mode 0 resets it, mode 1
   starts it at step 10, mode 3 jumps to step 20; otherwise (and after
   mode 3) count a tick and run the step: 0 loads the world file, 10 plays
   animation 0x12, 11 waits for flag 0xBB then sets up owner 0x1F and jumps
   to 20, 20 resets to step 1 and returns 0. Returns 1 while running.
   Separate /GS exits return volatiles of distinct types. */
int m1_WorldScriptBA930(int mode, M1Script22 *s)
{
    char path[0x100];

    if (mode == 0) {
        s->flags = 0;
        s->step = 0;
        s->ticks = 0;
        {
            volatile int16_t one = 1;
            return one;
        }
    }
    if (mode == 1) {
        s->flags |= 1;
        s->step = 10;
        s->ticks = 0;
        {
            volatile int8_t one = 1;
            return one;
        }
    }
    if (mode == 3) {
        s->flags = 0;
        s->step = 20;
    }
    s->ticks++;
    switch (s->step) {
    case 0:
        a6b_Printf2(path, m1_fmtWorld2763B0, m1_worldA41316C, m1_worldB413170);
        m1_lightTimes428EC0 = sub_00037550(path, 0);
        s->step++;
        break;
    case 10:
        sub_000A43C0(1, 0x12);
        s->step++;
        break;
    case 11:
        if (r2b_TestBit(0xBB) == 0) {
            sub_000A44F0(0x1F, 0);
            m1_SetOwnedAnimA4560(0x1F, -1);
            sub_000A4610(0x1F);
            m1_StopOwnedSoundsA4670(0x1F);
            m1_FlagOwnedA4970(0x1F, 0x40);
            sub_000A43C0(1, -1);
            sub_000A42F0(1, 3);
            s->step = 20;
        }
        break;
    case 20:
        s->flags = 0;
        s->step = 1;
        return 0;
    }
    return 1;
}
