/* Area m1, file 605: idle reaction pick (0x000FE3E0). Names inferred. */
#include <stdint.h>

typedef struct M1Mn605 {
    uint8_t  unk00[0x8C];
    void    *obj8C;            /* +0x8C object (position at +0x60) */
} M1Mn605;

extern M1Mn605 *m1_minion3F6120;
extern uint8_t *g_playerObj;                     /* 0x00420E98 */
extern const int8_t m1_idleNear318E98[16];       /* 0x00318E98 */
extern const int8_t m1_idleMid318EA8[16];        /* 0x00318EA8 */
extern const int8_t m1_idleFar318EB8[16];        /* 0x00318EB8 */
extern const int8_t m1_idleNearS318EC8[16];      /* 0x00318EC8 */
extern const int8_t m1_idleMidS318ED8[16];       /* 0x00318ED8 */
extern const int8_t m1_idleFarS318EE8[16];       /* 0x00318EE8 */
float   sub_001B2770(const void *a, const void *b);   /* distance */
int32_t sub_001C7EE1(void);                           /* rand */
int16_t sub_000F69C0(void);
int     r2c_CountA6(const void *k);                   /* 0x000F5FB0 */
void    sub_000FE2E0(int k);

/* 0x000FE3E0: pick an idle reaction from a random slot of one of six tables,
   by distance to the player (<= 40, <= 80, farther), whether 0x000F69C0
   is set and whether the minion's kind count is 2. */
void m1_PlIdleA0FE3E0(void)
{
    void **o = &m1_minion3F6120->obj8C;
    float d;
    uint32_t r;
    int16_t s;
    int c;
    volatile uint32_t k;    /* keeps the modulo a div (cl would multiply) */
    d = sub_001B2770((uint8_t *)*o + 0x60, g_playerObj + 0x60);
    r = sub_001C7EE1() & 0xF;
    s = sub_000F69C0();
    c = r2c_CountA6(*o);
    if (d <= 40.0f) {
        if (c == 2)
            sub_000FE2E0((int8_t)9);
        else if (s)
            sub_000FE2E0(m1_idleNearS318EC8[r]);
        else
            sub_000FE2E0(m1_idleNear318E98[r]);
        return;
    }
    if (d <= 80.0f) {
        if (c == 2) {
            if (s) {
                sub_000FE2E0(m1_idleMidS318ED8[r % (k = 11, k)]);
                return;
            }
            r &= 7;
            goto mid;
        }
        if (s) {
            sub_000FE2E0(m1_idleMidS318ED8[r]);
            return;
        }
mid:
        sub_000FE2E0(m1_idleMid318EA8[r]);
        return;
    }
    if (s)
        sub_000FE2E0(m1_idleFarS318EE8[r % (k = 10, k)]);
    else
        sub_000FE2E0(m1_idleFar318EB8[r & 7]);
}
