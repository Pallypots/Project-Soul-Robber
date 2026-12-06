/* Area m1, file 633: run decision (0x00140C20). Names inferred. */
#include <stdint.h>

typedef int (*M1Check633)(void *o, void *h, const void *tbl);
typedef struct M1Rig633 { uint8_t unk00[0x18]; float wait18; } M1Rig633;
typedef struct M1Step633 {
    uint8_t   unk000[0xFC];
    float     angFC;          /* +0xFC */
    float     dist100;        /* +0x100 */
    uint8_t   unk104[0x278 - 0x104];
    M1Rig633 *rig278;         /* +0x278 */
} M1Step633;
typedef struct M1Obj633 { uint8_t unk000[0x128]; uint8_t b128; } M1Obj633;
extern float m1_frameTime42C858;       /* 0x0042C858 */
extern M1Check633 m1_chkFn31D0B8, m1_chkFn31D0CC, m1_chkFn31D0C0;
extern const uint8_t m1_chkTbl2797C8[], m1_chkTbl279818[], m1_tbl2797E8[];
void  sub_00113CB0(float *v, float a, int b);
float sub_001A3F30(float x);
int   aab_Rand(void);
void  sub_00113480(void *h, int32_t k);
void  sub_00113040(void *o, void *h, int state);

/* 0x00140C20: run decision: count the wait down at half speed, then by the
   check tables (state 0xA, 0x29, 0x13), ground flags (0x29), the distance
   and angle (0x29 when within 50 and under 40 degrees) and, once the wait is
   at most 20, a random pick (0x12, or 0xB one time in 16); switches state. */
void m1_RunPick140C20(M1Obj633 *o, M1Step633 *h)
{
    float *w = &h->rig278->wait18;
    float a;
    int st;
    int r;
    volatile int t;           /* keeps the orig's setge/dec/and pick (cl would use a select) */

    sub_00113CB0(w, m1_frameTime42C858 * 0.5f, 0);
    a = sub_001A3F30(h->angFC);
    if (m1_chkFn31D0B8(o, h, m1_chkTbl2797C8)) {
        st = 0xA;
    } else if (m1_chkFn31D0CC(o, h, m1_chkTbl279818)) {
        st = 0x29;
    } else if (m1_chkFn31D0C0(o, h, m1_tbl2797E8)) {
        st = 0x13;
    } else if (o->b128 & 7) {
        st = 0x29;
    } else if (h->dist100 >= 50.0f && 0.6981317f >= a) {
        st = 0x29;
    } else {
        if (!(*w <= 20.0f))
            return;
        r = aab_Rand() % 16;
        t = r >= 1;
        t = t - 1;
        t = t & -7;
        st = t + 0x12;
    }
    sub_00113480(h, 3);
    sub_00113040(o, h, st);
}
