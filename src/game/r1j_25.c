/* Area r1j, group 25: debug chapter-select menu 0x0004D9E0. Names inferred. */
#include "r1j.h"

/* 0x002C7E40: debug chapter list, 16 bytes per entry. */
typedef struct R1jDbgChapter {
    int32_t movie00;            /* nonzero: entry starts a movie (step 0x10) */
    int32_t id04;
    int32_t world08;
    int32_t room0C;
} R1jDbgChapter;
extern const R1jDbgChapter r1j_dbgChapters2C7E40[];  /* 0x002C7E40 */
extern uint32_t r1j_dbgUnlocked413410[];             /* 0x00413410 bit set */
extern uint32_t *m1_padMasks2C4AE8;                  /* 0x002C4AE8 [0] confirm, [1] cancel */
extern int32_t r1h_busy3E0540;                       /* 0x003E0540 */
extern int32_t r1h_g3E00CC;                          /* 0x003E00CC */
extern int32_t a30_g41316C, a30_g413170;
extern int8_t  m1_rumbleOn413142;                    /* 0x00413142 */
extern int8_t  m1_opt413147;                         /* 0x00413147 */
extern uint8_t a4c_obj428F40[];                      /* 0x00428F40 */

int   sub_00079460(void);
int   sub_0004ECD0(int pad);
int   sub_0004ECE0(int pad);
int   sub_0004ECF0(int pad);
int   sub_0004ED00(int pad);
int   sub_0004ED20(int pad);
int   sub_0004ED40(int pad);
short sub_00072FA0(void *o);
void  sub_00047BF0(int a);
void  sub_00036FD0(float t);
void  sub_00072F30(void *o, int a, float t, int b, int c);
void  sub_000325A0(int on);
void  r1j_MenuTexRelease(void);
void  sub_0004BD70(void);
void  sub_0004BD80(void);
void  sub_0005EB40(int a);
void  sub_0019C5E0(int a);
void  sub_001A0D30(int a, int b);
int   sub_000D9A70(int id);
int   sub_0004BFA0(void);
int   sub_00048A00(int a, int b);
void  sub_00072EE0(void *o, int a, float t, int b);
void  sub_00072EE0b(void *o, int a, float t, int b);
int   sub_000529F0(void);
void  sub_0019FCF0(int a, int b, int c, int d, int e, int f);

#define FLOW r1j_menuFlow
#define DBG  (&r1j_dbgChapters2C7E40[FLOW.top + FLOW.row])

/* 0x0004D9E0: debug chapter-select menu, one step per frame (step in
   0x003E0004). */
void r1j_DebugChapterMenu4D9E0(void)
{
    int pressed, held;

    if (sub_00079460() && r1h_busy3E0540 == 0)
        return;
    sub_0004ECD0(0);
    pressed = sub_0004ECE0(0);
    held = sub_0004ECF0(0);
    sub_0004ED00(0);
    pressed |= sub_0004ED20(0);
    held |= sub_0004ED40(0);
    switch (FLOW.step) {
    case 0:
        FLOW.step = 1;
        return;
    case 1:
        if (sub_00072FA0(a4c_obj428F40))
            return;
        FLOW.step++;
        return;
    case 2:
        if (held & 0x1000) {
            if (FLOW.row > 0) {
                FLOW.row--;
                sub_00048AF0(0);
                return;
            }
            if (FLOW.top > 0) {
                FLOW.top--;
                sub_00048AF0(0);
            }
            return;
        }
        if (held & 0x4000) {
            if (FLOW.row < 6) {
                FLOW.row++;
                sub_00048AF0(0);
                return;
            }
            if (FLOW.top < 0x51) {
                FLOW.top++;
                sub_00048AF0(0);
            }
            return;
        }
        if (m1_padMasks2C4AE8[0] & pressed) {
            int i = FLOW.top + FLOW.row;
            int bit = 1 << (i % 32);
            if (r1j_dbgUnlocked413410[(i + ((i >> 31) & 31)) >> 5] & bit) {
                FLOW.nextMode = 1;
                FLOW.nextStep = 5;
                FLOW.nextA = 0;
                FLOW.nextB = 0;
                sub_00047BF0(0x12C);
                FLOW.step++;
                sub_00048AF0(1);
                return;
            }
            sub_00048AF0(4);
            return;
        }
        if (m1_padMasks2C4AE8[1] & pressed) {
            FLOW.nextMode = 5;
            FLOW.nextStep = 0;
            FLOW.nextA = 0;
            FLOW.nextB = 0;
            sub_00036FD0(128.0f);
            FLOW.step++;
            sub_00048AF0(2);
        }
        return;
    case 3:
        sub_00072F30(a4c_obj428F40, 1, 8.0f, 0, 2);
        FLOW.step++;
        return;
    case 4:
        if (sub_00072FA0(a4c_obj428F40))
            return;
        FLOW.mode = FLOW.nextMode;
        FLOW.step = FLOW.nextStep;
        FLOW.a = FLOW.nextA;
        FLOW.b = FLOW.nextB;
        return;
    case 5:
        ((volatile uint8_t *)g_sessionSlots[0].b)[0] = 0;
        ((volatile uint8_t *)g_sessionSlots[0].b)[1] = 0;
        ((volatile uint8_t *)g_sessionSlots[0].b)[2] = 0;
        ((volatile uint8_t *)g_sessionSlots[0].b)[3] = 0;
        ((volatile uint8_t *)g_sessionSlots[1].b)[0] = 0;
        ((volatile uint8_t *)g_sessionSlots[1].b)[1] = 0;
        ((volatile uint8_t *)g_sessionSlots[1].b)[2] = 0;
        ((volatile uint8_t *)g_sessionSlots[1].b)[3] = 0;
        g_sessionSlots[0].scale = 1.0f;
        g_sessionSlots[1].scale = 1.0f;
        FLOW.step = DBG->movie00 ? 0x10 : 0x20;
        return;
    case 0x10:
        r1h_busy3E0540 = 1;
        sub_000325A0(1);
        r1h_g3E00CC = 1;
        r1j_MenuTexRelease();
        sub_00058540(sub_0004BD70, 0);
        FLOW.step++;
        return;
    case 0x11:
        if (sub_00057E90())
            return;
        a30_g41316C = DBG->world08;
        a30_g413170 = DBG->room0C;
        sub_00058540(sub_0004BD80, 0);
        FLOW.step++;
        return;
    case 0x13: {
        int id;
        sub_0005EB40(0);
        id = DBG->id04;
        sub_0019C5E0(0);
        sub_001A0D30(0xB, id);
        FLOW.step++;
        return;
    }
    case 0x14:
        r1h_busy3E0540 = 1;
        sub_000325A0(1);
        ((volatile uint8_t *)g_sessionSlots[0].b)[0] = 0;
        ((volatile uint8_t *)g_sessionSlots[0].b)[1] = 0;
        ((volatile uint8_t *)g_sessionSlots[0].b)[2] = 0;
        ((volatile uint8_t *)g_sessionSlots[0].b)[3] = 0;
        g_sessionSlots[0].scale = 1.0f;
        ((volatile uint8_t *)g_sessionSlots[1].b)[0] = 0;
        ((volatile uint8_t *)g_sessionSlots[1].b)[1] = 0;
        ((volatile uint8_t *)g_sessionSlots[1].b)[2] = 0;
        ((volatile uint8_t *)g_sessionSlots[1].b)[3] = 0;
        g_sessionSlots[1].scale = 1.0f;
        sub_0005EB40(m1_rumbleOn413142);
        sub_00058540(sub_0004BD70, 0);
        FLOW.step++;
        return;
    case 0x15:
        if (sub_00057E90())
            return;
        a30_g41316C = 0;
        if (sub_000D9A70(0xF1))
            a30_g413170 = 3;
        else
            a30_g413170 = sub_000D9A70(0xF2) ? 4 : 5;
        sub_00058540(sub_0004BD80, 0);
        FLOW.step++;
        return;
    case 0x12:
    case 0x16:
        if (sub_00057E90())
            return;
        ((volatile uint8_t *)g_sessionSlots[0].b)[0] = 0;
        ((volatile uint8_t *)g_sessionSlots[0].b)[1] = 0;
        ((volatile uint8_t *)g_sessionSlots[0].b)[2] = 0;
        ((volatile uint8_t *)g_sessionSlots[0].b)[3] = 0;
        ((volatile uint8_t *)g_sessionSlots[1].b)[0] = 0;
        ((volatile uint8_t *)g_sessionSlots[1].b)[1] = 0;
        ((volatile uint8_t *)g_sessionSlots[1].b)[2] = 0;
        ((volatile uint8_t *)g_sessionSlots[1].b)[3] = 0;
        g_sessionSlots[0].scale = 1.0f;
        g_sessionSlots[1].scale = 1.0f;
        FLOW.step++;
        return;
    case 0x17:
        if (sub_0004BFA0())
            return;
        r1h_busy3E0540 = 0;
        sub_000325A0(0);
        sub_00048A00(0x20, 0x3E8);
        sub_00072EE0b(a4c_obj428F40, 1, 8.0f, 2);
        FLOW.step = 0;
        return;
    case 0x20: {
        int id = DBG->id04;
        int opt = m1_opt413147 != 0;
        int v;
        if (id == 0) {
            v = sub_000529F0() ? 9 : 0;
        } else {
            volatile int k = id;
            if (k >= 1 && k <= 3)
                v = 0;
            else
                v = 9;
        }
        sub_0019FCF0(id, 0, v, opt, 1, 0);
        sub_001A0D30(6, 0);
        FLOW.step++;
        return;
    }
    case 0x21:
        sub_00048A00(0x20, 0x3E8);
        sub_00072EE0(a4c_obj428F40, 1, 8.0f, 2);
        FLOW.step = 0;
        return;
    }
}
