/* Area m1, file 573: helper circling step around the player (0x000FD9D0). Names inferred. */
#include <stdint.h>

typedef struct M1Pos573 { uint8_t unk00[0x60]; float pos60[4]; } M1Pos573;
typedef struct M1Cam573 { uint8_t unk00[0x54]; float yaw54; } M1Cam573;
typedef struct M1Ctx573 { uint8_t unk00[0x6C]; int32_t kind6C; } M1Ctx573;
typedef struct M1Helper573 {
    uint8_t   unk000[0x8C];
    M1Cam573 *cam8C;           /* +0x8C */
    uint8_t   unk090[0xA8 - 0x90];
    float     stepA8;          /* +0xA8 */
    uint8_t   unk0AC[0xC0 - 0xAC];
    int32_t   sideC0;          /* +0xC0 */
    float     yawC4;           /* +0xC4 */
    uint8_t   unk0C8[4];
    int32_t   closeCC;         /* +0xCC */
    float     facingD0;        /* +0xD0 */
} M1Helper573;

extern M1Helper573 *m1_helper3F611C;
extern M1Pos573 *g_playerObj;
extern float a50_frameUnits;              /* 0x0042C858 */
float sub_000F7720(void *o, const void *pt);      /* signed angle from o to pt */
void  m1_AngWrap0F5ED0(float *a);
float sub_001A3EE0(float a);                      /* sin */
float sub_001A3ED0(float a);                      /* cos */
float sub_001A3EC0(float y, float x);             /* atan2 */
float sub_001B2770(const float *a, const float *b);   /* flat distance */
void  sub_001AD9F0(float *d, const float *a, const float *b);   /* d = a - b */
void  sub_000F3D10(void *o, void *c, int st);
void  m1_HelperRangeFD5F0(void);

/* 0x000FD9D0: kind 3 closes in on the player and kind 4 backs away (turning
   toward or away from it), until in range; once in range, circle around the
   player and change state when its facing passes the helper's. Then face
   the camera and run the range check. */
void m1_HelperCircle0FD9D0(M1Pos573 *o, M1Ctx573 *c)
{
    M1Helper573 *h = m1_helper3F611C;
    int32_t *close = &h->closeCC;
    float d, lim, a, s1, c1, s2, c2, v[4];

    if (!*close) {
        d = sub_000F7720(o, g_playerObj->pos60);
        if (c->kind6C == 3) {
            lim = a50_frameUnits * 0.020943953f;
            if (d > lim)
                d = lim;
            else if (0.0f - lim > d)
                d = 0.0f - lim;
            h->yawC4 -= d;
        } else if (c->kind6C == 4) {
            lim = a50_frameUnits * 0.020943953f;
            if (d > lim)
                d = lim;
            else if (0.0f - lim > d)
                d = 0.0f - lim;
            h->yawC4 += d;
        }
        m1_AngWrap0F5ED0(&h->yawC4);
        o->pos60[0] += sub_001A3EE0(h->yawC4) * h->stepA8;
        o->pos60[2] += sub_001A3ED0(h->yawC4) * h->stepA8;
        d = sub_001B2770(o->pos60, g_playerObj->pos60);
        if (c->kind6C == 3) {
            if (43.0f > d)
                *close = 1;
        } else if (c->kind6C == 4) {
            if (d > 37.0f)
                *close = 1;
        }
    } else {
        sub_001AD9F0(v, o->pos60, g_playerObj->pos60);
        a = 3.1415927f - sub_001A3EC0(v[0], v[2]);
        h->facingD0 = a;
        if (a > 3.1415927f)
            h->facingD0 = a - 6.2831855f;
        if (h->sideC0 == 0) {
            if (c->kind6C == 3)
                h->yawC4 -= a50_frameUnits * 0.054105207f;
            else if (c->kind6C == 4)
                h->yawC4 += a50_frameUnits * 0.054105207f;
        } else if (h->sideC0 == 1) {
            if (c->kind6C == 3)
                h->yawC4 += a50_frameUnits * 0.054105207f;
            else if (c->kind6C == 4)
                h->yawC4 -= a50_frameUnits * 0.054105207f;
        }
        m1_AngWrap0F5ED0(&h->yawC4);
        o->pos60[0] += sub_001A3EE0(h->yawC4) * h->stepA8;
        o->pos60[2] += sub_001A3ED0(h->yawC4) * h->stepA8;
        s1 = sub_001A3EE0(h->facingD0);
        c1 = sub_001A3ED0(h->facingD0);
        s2 = sub_001A3EE0(h->yawC4);
        c2 = sub_001A3ED0(h->yawC4);
        d = sub_001A3EC0(s1, c1) - sub_001A3EC0(s2, c2);
        m1_AngWrap0F5ED0(&d);
        if (c->kind6C == 3) {
            if (!(0.0f < d))
                sub_000F3D10(m1_helper3F611C->cam8C, m1_helper3F611C, 2);
        } else if (c->kind6C == 4) {
            if (d >= 0.0f)
                sub_000F3D10(m1_helper3F611C->cam8C, m1_helper3F611C, 2);
        }
    }
    a = 0.0f - m1_helper3F611C->yawC4 - 1.5707964f;
    m1_helper3F611C->cam8C->yaw54 = a;
    if (-3.1415927f > a)
        m1_helper3F611C->cam8C->yaw54 += 6.2831855f;   /* += keeps one shared exit */
    m1_HelperRangeFD5F0();
}
