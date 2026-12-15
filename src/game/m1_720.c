/* Area m1, file 720: seven-lamp puzzle script (0x000AF380). Names inferred. */
#include <stdint.h>

typedef struct M1LampRow720 { int32_t litBit; int32_t doneBit; int32_t endBit; } M1LampRow720;   /* event bits */
typedef struct M1LampSt720 { uint32_t flags; int32_t step; int32_t i08; } M1LampSt720;

extern M1LampRow720 m1_lampRows2E4F38[7];
extern int32_t  m1_lampDone2E4F3C[];        /* 0x002E4F3C = &m1_lampRows2E4F38[0].doneBit */
extern int32_t  m1_lampEnd2E4F40[];         /* 0x002E4F40 = &m1_lampRows2E4F38[0].endBit */
extern int32_t  m1_worldB413170;
extern uint8_t *g_playerObj;

int   sub_000A2CE0(int slot, int f);        /* test slot flag */
void  sub_000A2CC0(int slot, int f);        /* clear slot flag */
void  sub_000A2CA0(int slot, int f);        /* set slot flag */
int   sub_000A3510(int slot, int a);
void  sub_000A34B0(int slot, int k, int a);
void  m1_LightPos0A4250(int slot, float *v);
void  sub_000A4270(int slot, float *v);
void *m1_SlotObj0A42A0(int slot);
float b1b_EnemyAim(void *o, const float *target);
void  m1_SpawnKindED630(int a, int kind, float *pos, float *rot, int b);
int   sub_000D9A70(int bit);
void  sub_000D9AB0(int bit);
void  sub_000D9B30(int bit);
int   sub_001C7EE1(void);

/* 0x000AF380: script step for the seven lamps (slots 0x16..0x1C).
   Message 0 resets, 1 starts at step 10, 3 jumps to 99. Step 10 (world
   2 only) resets the lamps, collects the lit ones and, unless event
   0x3D7 or a finished lamp, picks one at random to start; step 11
   handles each lamp touched (flag 0x2000): already started ones set
   their done bit, others spawn effect 0x1A facing the player; step 20
   finishes. */
int m1_LampScriptAF380(int msg, int unused, M1LampSt720 *st)
{
    float rot[4], pos[4];
    int list[7];
    int i, k, n, sum, r, j;
    volatile int vj, vk;
    int32_t *e;
    float a;

    pos[0] = 0.0f; pos[1] = 0.0f; pos[2] = 0.0f; pos[3] = 0.0f;
    rot[0] = 0.0f; rot[1] = 0.0f; rot[2] = 0.0f; rot[3] = 0.0f;
    if (msg == 0) {
        st->flags = 0;
        st->step = 0;
        st->i08 = 0;
        return 1;
    }
    if (msg == 1) {
        st->flags |= 1;
        st->step = 10;
        st->i08 = -1;
        return 1;
    }
    if (msg == 3) {
        st->flags = 0;
        st->step = 0x63;
    }
    switch (st->step) {
    case 10:
        if (m1_worldB413170 != 2)
            break;
        n = 0;
        sum = 0;
        e = m1_lampDone2E4F3C;
        i = 0x16;
        do {
            sub_000A2CC0(i, 0x2000);
            sub_000A2CC0(i, 0x200);
            sub_000A2CA0(i, 0x80);
            list[i - 0x16] = -1;
            if (sub_000D9A70(e[-1]))
                list[n++] = i - 0x16;
            else
                sub_000A2CC0(i, 0x80);
            sum += sub_000D9A70(*e);
            i++;
            e += 3;
            vj = i - 0x16;          /* volatile: keeps the original's i - 0x16 < 7 test */
        } while (vj < 7);
        if (n == 0)
            break;
        if (!sub_000D9A70(0x3D7) && sum == 0) {
            r = sub_001C7EE1() % n;
            if (r < 0)
                r = 0;
            if (r > n)
                r = n;
            j = list[r];
            sub_000A2CA0(j + 0x16, 0x200);
            sub_000A34B0(j + 0x16, j, 0);
        }
        st->step++;
        return 1;
    case 11:
        e = m1_lampEnd2E4F40;
        i = 0x16;
        vk = 7;                     /* volatile: cl would form 7 as 0x16 - 0xF */
        k = vk;
        do {
            if (!sub_000A2CE0(i, 0x2000))
                goto next;
            sub_000A2CC0(i, 0x2000);
            if (sub_000A2CE0(i, 0x200)) {
                sub_000D9AB0(m1_lampDone2E4F3C[sub_000A3510(i, 0) * 3]);
            } else {
                m1_LightPos0A4250(i, pos);
                sub_000A4270(i, rot);
                rot[3] = 0.0f;
                rot[2] = 0.0f;
                rot[0] = 0.0f;
                rot[1] = b1b_EnemyAim(m1_SlotObj0A42A0(i), (float *)(g_playerObj + 0x60)) + rot[1];
                a = rot[1];
                if (a > 3.1415927f) {
                    do
                        a -= 6.2831855f;
                    while (a > 3.1415927f);
                    rot[1] = a;
                }
                if (-3.1415927f > a) {
                    do
                        a += 6.2831855f;
                    while (-3.1415927f > a);
                    rot[1] = a;
                }
                m1_SpawnKindED630(4, 0x1A, pos, rot, 1);
            }
            sub_000D9B30(e[-2]);
            sub_000D9AB0(*e);
        next:
            i++;
            e += 3;
        } while (--k);
        return 1;
    case 20:
        st->flags = 0;
        st->step = 0;
        return 0;
    default:
        return 1;
    }
    st->step = 20;
    return 1;
}
