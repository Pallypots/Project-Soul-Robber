/* Area m1, file 648: helper idle reaction pick (0x00100120). Names inferred. */
#include <stdint.h>

typedef struct M1Body648 { uint8_t unk00[0x60]; float pos60[4]; } M1Body648;
typedef struct M1Ctl648 { uint8_t unk00[0x8C]; M1Body648 *body8C; } M1Ctl648;
extern M1Ctl648  *m1_ctl3F6128;         /* 0x003F6128 */
extern M1Body648 *g_playerObj;          /* 0x00420E98 */
/* 16-entry reaction tables: near, middle, far; plain and alternate. */
extern const int8_t m1_idleNear318F58[16], m1_idleMid318F68[16], m1_idleFar318F78[16];
extern const int8_t m1_idleNearB318F88[16], m1_idleMidB318F98[16], m1_idleFarB318FA8[16];
float r4_DistanceXZ(const float *a, const float *b);   /* 0x001B2770 */
int   sub_001C7EE1(void);                               /* rand */
int16_t sub_000F69C0(void);
int   r2c_CountA6(M1Body648 *b);                        /* 0x000F5FB0 */
int   r2c_CountState6C(M1Body648 *b);                   /* 0x000F6030 */
void  sub_00100020(int v);
/* aliases of 0x00100020: keep each branch's call apart */
void  sub_00100020b(int v);
void  sub_00100020c(int v);
void  sub_00100020d(int v);
void  sub_00100020e(int v);
void  sub_00100020f(int v);
void  sub_00100020g(int v);
void  sub_00100020h(int v);
void  sub_00100020i(int v);
void  sub_00100020j(int v);
void  sub_00100020k(int v);

/* 0x00100120: pick the helper's idle reaction from its distance to the
   player: sometimes (one in six while 0x000F6030 counts something and
   nothing counts for 0x000F5FB0) reaction 0x21 when farther than 40;
   otherwise reaction 9 when near and the count is 2, else a random entry of
   the near (up to 40), middle (up to 80) or far table, the B tables when
   0x000F69C0 is set (the middle B table indexed mod 5 at count 2). */
void m1_PlIdleB100120(void)
{
    float dist;
    int r, a;
    int16_t alt;
    int8_t v;
    volatile uint32_t five = 5;   /* keeps the original's div by 5 */

    dist = r4_DistanceXZ(m1_ctl3F6128->body8C->pos60, g_playerObj->pos60);
    r = sub_001C7EE1() & 0xF;
    alt = sub_000F69C0();
    a = r2c_CountA6(m1_ctl3F6128->body8C);
    if (r2c_CountState6C(m1_ctl3F6128->body8C) && sub_001C7EE1() % 6 == 0
        && dist > 40.0f && a == 0) {
        sub_00100020(0x21);
        return;
    }
    if (dist <= 40.0f) {
        if (a == 2) {
            v = 9;
            sub_00100020b(v);
            return;
        }
        if (alt) {
            v = m1_idleNearB318F88[r];
            sub_00100020c(v);
            return;
        }
        v = m1_idleNear318F58[r];
        sub_00100020d(v);
        return;
    }
    if (dist <= 80.0f) {
        if (a == 2) {
            if (alt) {
                v = m1_idleMidB318F98[(uint32_t)r % five];
                sub_00100020e(v);
                return;
            }
            r &= 7;
            goto mid;
        }
        if (alt) {
            v = m1_idleMidB318F98[r];
            sub_00100020g(v);
            return;
        }
mid:
        v = m1_idleMid318F68[r];
        sub_00100020h(v);
        return;
    }
    if (alt) {
        v = m1_idleFarB318FA8[r];
        sub_00100020i(v);
        return;
    }
    v = m1_idleFar318F78[r];
    sub_00100020j(v);
}
