/* Area m1, file 572: helper turn-and-walk toward the player (0x000FCE30). Names inferred. */
#include <stdint.h>

typedef struct M1Pos572 { uint8_t unk00[0x60]; float pos60[4]; } M1Pos572;
typedef struct M1Cam572 { uint8_t unk00[0x54]; float yaw54; uint8_t unk58[8]; float pos60[4]; } M1Cam572;
typedef struct M1Ctx572 { uint8_t unk00[0x6C]; int32_t kind6C; } M1Ctx572;
typedef struct M1Helper572 {
    uint8_t   unk000[0x8C];
    M1Cam572 *cam8C;           /* +0x8C */
    uint8_t   unk090[0xA8 - 0x90];
    float     stepA8;          /* +0xA8 */
    float     timerAC;         /* +0xAC */
    uint8_t   unk0B0[0xC0 - 0xB0];
    int32_t   flagC0;          /* +0xC0 */
    float     yawC4;           /* +0xC4 */
    float     rateC8;          /* +0xC8 */
    uint8_t   unk0CC[0xDC - 0xCC];
    int32_t   turnedDC;        /* +0xDC */
    uint8_t   unk0E0[0xF0 - 0xE0];
    float     fF0;             /* +0xF0 */
    float     distF4;          /* +0xF4 */
} M1Helper572;

extern M1Helper572 *m1_helper3F611C;
extern M1Pos572 *g_playerObj;
extern float a50_frameUnits;              /* 0x0042C858 */
extern float a50_frameSeconds;            /* 0x0042C85C */
extern float a50_framesPerSecond;         /* 0x0042C964 */
extern float afc_vec318E18[4];
float sub_000F7720(void *o, const void *pt);      /* signed angle from o to pt */
int   aab_Effect494D0(int id, void *pos, int arg);
void  m1_AngWrap0F5ED0(float *a);
float sub_001A3EE0(float a);                      /* sin */
float sub_001A3ED0(float a);                      /* cos */
float sub_000FB4A0(const float *p);
void  sub_000F3D10(void *o, void *c, int st);

/* 0x000FCE30: turn the helper toward the player (snap with an effect once
   lined up, else clamp the turn per frame), walk o forward along the yaw,
   face the camera, and start the next state when the walk is long enough
   or the camera is far off to the side. */
void m1_HelperWalk0FCE30(M1Pos572 *o, M1Ctx572 *c)
{
    M1Helper572 *h = m1_helper3F611C;
    int done = 0;
    float d, lim, a;

    d = sub_000F7720(o, g_playerObj->pos60);
    if (!h->turnedDC) {
        if (!(0.11344641f < d) && !(d < -0.11344641f)) {
            h->turnedDC = 1;
            aab_Effect494D0(0x16F, o->pos60, 1);
            goto walk;
        }
        lim = a50_frameUnits * 0.045378558f;
        if (d > lim)
            d = lim;
        else if (0.0f - lim > d)
            d = 0.0f - lim;
        h->yawC4 -= d;
        m1_AngWrap0F5ED0(&h->yawC4);
        if (h->distF4 > 200.0f)
            done = 1;
    } else {
        if (h->timerAC > 0.0f) {
            h->timerAC -= a50_frameSeconds;
            lim = a50_frameUnits * 0.019198623f;
        } else
            lim = a50_frameUnits * 0.0017453294f;
        if (d > lim)
            d = lim;
        else if (0.0f - lim > d)
            d = 0.0f - lim;
        h->yawC4 -= d;
        m1_AngWrap0F5ED0(&h->yawC4);
    }
walk:
    o->pos60[0] += sub_001A3EE0(h->yawC4) * (77.0f / a50_framesPerSecond);
    o->pos60[2] += sub_001A3ED0(h->yawC4) * (77.0f / a50_framesPerSecond);
    a = 0.0f - m1_helper3F611C->yawC4 - 1.5707964f;
    m1_helper3F611C->cam8C->yaw54 = a;
    if (-3.1415927f > a)
        m1_helper3F611C->cam8C->yaw54 = a + 6.2831855f;
    h->distF4 = h->stepA8 + h->distF4;
    if (h->turnedDC) {
        d = sub_000F7720(o, g_playerObj->pos60);
        if (d > 0.69813174f && -0.69813174f > d && h->distF4 >= 200.0f)
            done = 1;
        d = sub_000F7720(o, afc_vec318E18);
        if ((d > 1.6580628f || -1.6580628f > d) && sub_000FB4A0(m1_helper3F611C->cam8C->pos60) > 90.0f)
            goto next;
    }
    if (!done)
        return;
next:
    if (c->kind6C == 8)
        h->flagC0 = 1;
    m1_helper3F611C->stepA8 = 40.0f / a50_framesPerSecond;
    m1_helper3F611C->rateC8 = m1_helper3F611C->stepA8 * 0.0039788736f * 6.2831855f;
    h->timerAC = 3.8f;
    h->fF0 = 120.0f;
    sub_000F3D10(m1_helper3F611C->cam8C, m1_helper3F611C, 3);
}
