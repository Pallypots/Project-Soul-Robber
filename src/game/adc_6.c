/* Area adc, file 6: Jack's scripted walk along six marks (0x000DEA40). Names inferred. */
#include "adc.h"
#include "m1_curve.h"

extern uint8_t  ae0_obj3E1270[];          /* 0x003E1270 camera object */
extern int32_t  m1_jackState420078;       /* 0x00420078 */
extern float    m1_statF41FFD4;           /* 0x0041FFD4 */
extern float    m1_frameUnits42C858;      /* 0x0042C858 frame time in 1/60 s units */
extern float    m1_fps42C964;             /* 0x0042C964 */
void  sub_00019000(void *cam, int mode);
void  sub_0001AB00(void *cam, int a, int b, int c, int d);
void  sub_0019BE90(int id);
void  sub_000D1930(PlayerStats *p);
void  sub_000D1CA0(PlayerStats *p, const float *pos);
void  sub_001AD9F0(float *d, const float *a, const float *b);   /* d = a - b */
void  sub_001AD7E0(float *d, const float *a);                   /* normalize */
void  sub_001ADBA0(float *d, const float *a, float s);          /* scale */
void  sub_001ADCD0(float *d, const float *a, const float *b, float t); /* lerp */
int   sub_00036D40(void);
/* second names for 0x62050 and 0x61C50 so cl keeps step 5's key setup apart
   from the identical one in step 7 */
void  sub_00062050b(M1Curve *c, float *buf, int n);
void  sub_00061C50b(M1Curve *c, int n);

#define P (&m1_paths424040[0])

/* Load three keys (start a, middle m, end e) into the x/y/z curves of
   path 0, at times 0, 0.5 and 1. */
#define PATH_KEYS(a, m, e)  PATH_KEYS_F(sub_00062050, sub_00061C50, a, m, e)
#define PATH_KEYS_F(carve, build, a, m, e)                      \
    PATH_KEY1(carve, build, 0, a, m, e);                        \
    PATH_KEY1(carve, build, 1, a, m, e);                        \
    PATH_KEY1(carve, build, 2, a, m, e)
#define PATH_KEY1(carve, build, k, a, m, e)                     \
    carve(&P->c[k], P->buf[k], 3);                              \
    P->c[k].v[0] = (a)[k];                                      \
    P->c[k].v[1] = (m)[k];                                      \
    P->c[k].v[2] = (e)[k];                                      \
    P->c[k].t[0] = 0.0f;                                        \
    P->c[k].t[1] = 0.5f;                                        \
    P->c[k].t[2] = 1.0f;                                        \
    build(&P->c[k], 3)

/* Step path 0 (clamped at 1) and move Jack's model to the point. */
#define PATH_STEP(pos)                                          \
    P->t += P->dt;                                              \
    if (P->t > 1.0f)                                            \
        P->t = 1.0f;                                            \
    (pos)[0] = sub_00062080(&P->c[0], P->t);                    \
    (pos)[1] = sub_00062080(&P->c[1], P->t);                    \
    (pos)[2] = sub_00062080(&P->c[2], P->t);                    \
    (pos)[3] = 1.0f;                                            \
    PlayerObj_ForwardFD8(&g_stats, pos)

/* 0x000DEA40: one step of the scripted walk (step in 0x003EDD04, mark index
   in 0x003EDD0C). Jack is placed on mark 0 facing mark 1, walks a curved
   path to the next mark (bending through the halfway point or, near the
   end, 70% of the way and 10 units lower), plays the turn animations
   0x76/0x77 once, then eases into the last mark and waits until he is below
   y = -119.159. Step 11 resets. Returns 1 while running, 0 when done. */
int adc_WalkMarks(void)
{
    float pos[4];
    float dir[4];
    float mid[4];
    float pts[6][4];
    volatile int m;

    pts[0][0] = 115.374f; pts[0][1] = -74.132f;  pts[0][2] = -255.996f; pts[0][3] = 1.0f;
    pts[1][0] = 104.255f; pts[1][1] = -87.009f;  pts[1][2] = -235.862f; pts[1][3] = 1.0f;
    pts[2][0] = 82.017f;  pts[2][1] = -108.227f; pts[2][2] = -195.595f; pts[2][3] = 1.0f;
    pts[3][0] = 73.031f;  pts[3][1] = -115.986f; pts[3][2] = -179.321f; pts[3][3] = 1.0f;
    pts[4][0] = 62.437f;  pts[4][1] = -125.113f; pts[4][2] = -160.142f; pts[4][3] = 1.0f;
    pts[5][0] = 31.31f;   pts[5][1] = -140.039f; pts[5][2] = -103.775f; pts[5][3] = 1.0f;

    switch (adc_var3EDD04) {
    case 0:
        sub_00019000(ae0_obj3E1270, 3);
        sub_0001AB00(ae0_obj3E1270, 3, 2, 0, 1);
        PlayerObj_ClearFlags22(&g_stats);
        sub_000D1930(&g_stats);
        sub_0019BE90(3);
        sub_000D1CA0(&g_stats, pts[adc_var3EDD0C]);
        sub_001AD9F0(dir, pts[adc_var3EDD0C + 1], pts[adc_var3EDD0C]);
        sub_001AD7E0(dir, dir);
        sub_001ADBA0(dir, dir, 100.0f);
        sub_001ADAF0(dir, dir, pos);
        sub_000CF330(&g_stats, dir, 1.0f);
        adc_var3EDD0C++;
        break;
    case 1:
        PlayerObj_SetFlags(&g_stats, 0x1000000, 0);
        m = ((m1_jackState420078 != 2) - 1) & 0x200;
        adc_var3EDD10 = m + 3;
        PlayerObj_SetAnim(&g_stats, adc_var3EDD10);
        adc_var3EDD14 = 3.0f;
        sub_00036C00(0, 0, 0.5f);
        break;
    case 2:
        if (sub_00036D40() != 0)
            return 1;
        break;
    case 3:
        sub_000F5D40(pos, (uint8_t *)g_playerObj + 0x60);
        sub_001AD9F0(dir, pts[adc_var3EDD0C], pos);
        sub_001AD7E0(dir, dir);
        sub_001ADBA0(dir, dir, 100.0f);
        sub_001ADAF0(dir, dir, pos);
        sub_000CF330(&g_stats, dir, 1.0f);
        sub_001ADCD0(mid, pts[adc_var3EDD0C], pos, 0.5f);
        PATH_KEYS(pos, mid, pts[adc_var3EDD0C]);
        P->t = 0.0f;
        P->dt = 1.0f / (adc_var3EDD14 * 60.0f) * m1_frameUnits42C858;
        break;
    case 4:
        PATH_STEP(pos);
        if (!(P->t >= 1.0f))
            return 1;
        if (adc_var3EDD10 == 3 || adc_var3EDD10 == 0x203) {
            PlayerObj_SetAnim(&g_stats, 5);
            adc_var3EDD0C++;
            adc_var3EDD10 = 5;
            adc_var3EDD14 = 1.0f;
            adc_var3EDD04 = 3;
            return 1;
        }
        PlayerObj_SetAnim(&g_stats, 0x76);
        adc_var3EDD0C++;
        adc_var3EDD10 = 0x76;
        break;
    case 5:
        sub_000F5D40(pos, (uint8_t *)g_playerObj + 0x60);
        sub_001AD9F0(dir, pts[adc_var3EDD0C], pos);
        sub_001AD7E0(dir, dir);
        sub_001ADBA0(dir, dir, 100.0f);
        sub_001ADAF0(dir, dir, pos);
        sub_000CF330(&g_stats, dir, 1.0f);
        sub_001ADCD0(mid, pts[adc_var3EDD0C], pos, 0.7f);
        PATH_KEYS_F(sub_00062050b, sub_00061C50b, pos, mid, pts[adc_var3EDD0C]);
        goto start;
    case 6:
        PATH_STEP(pos);
        if (PlayerObj_TimerDone(&g_stats) == 0)
            return 1;
        if (adc_var3EDD10 == 0x76) {
            PlayerObj_SetAnim(&g_stats, 0x77);
            adc_var3EDD10 = 0x77;
            return 1;
        }
        if (adc_var3EDD08 == 0) {
            adc_var3EDD04 = 5;
            PlayerObj_SetAnim(&g_stats, 0x76);
            adc_var3EDD10 = 0x76;
            adc_var3EDD0C++;
            adc_var3EDD08++;
            return 1;
        }
        adc_var3EDD0C++;
        adc_var3EDD04++;
        return 1;
    case 7:
        sub_00048AF0(0x73);
        adc_var3EDD14 = 0.1f;
        PlayerObj_SetAnim(&g_stats, 0x85);
        PlayerObj_SetFlags(&g_stats, 0x3800000, 0);
        sub_000F5D40(pos, (uint8_t *)g_playerObj + 0x60);
        sub_001AD9F0(dir, pts[adc_var3EDD0C], pos);
        sub_001AD7E0(dir, dir);
        sub_001ADBA0(dir, dir, 100.0f);
        sub_001ADAF0(dir, dir, pos);
        sub_000CF330(&g_stats, dir, 1.0f);
        sub_001ADCD0(mid, pts[adc_var3EDD0C], pos, 0.7f);
        mid[1] -= 10.0f;
        PATH_KEYS(pos, mid, pts[adc_var3EDD0C]);
    start:
        P->t = 0.0f;
        P->dt = m1_frameUnits42C858 * 0.0166666675f;
        break;
    case 8:
        if (adc_var3EDD14 <= 0.0f) {
            sub_00048AF0(0x73);
            adc_var3EDD14 = 0.1f;
        } else {
            adc_var3EDD14 -= 1.0f / m1_fps42C964;
        }
        PATH_STEP(pos);
        if (!(P->t >= 1.0f))
            return 1;
        break;
    case 9:
        PlayerObj_ClearFlags22(&g_stats);
        sub_000D1930(&g_stats);
        m1_statF41FFD4 = 1.2f;
        PlayerObj_SetAnim(&g_stats, 0x53);
        break;
    case 10:
        sub_000F5D40(pos, (uint8_t *)g_playerObj + 0x60);
        if (!(pos[1] >= -119.159f))
            return 1;
        break;
    case 11:
        sub_00019000(ae0_obj3E1270, 1);
        adc_var3EDD04 = 0;
        adc_var3EDD08 = 0;
        adc_var3EDD0C = 0;
        adc_var3EDD10 = 0;
        adc_var3EDD14 = 0.0f;
        /* fall through */
    default:
        return 0;
    }
    adc_var3EDD04++;
    return 1;
}
