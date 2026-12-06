/* Area m1, file 664: turn-and-walk to a waypoint (0x00169F30). Names inferred. */
#include <stdint.h>

typedef struct M1WpT664 {
    uint32_t flags00;       /* +0x00 */
    uint8_t  unk04[4];
    float    f08;           /* +0x08 */
    uint8_t  unk0C[0x10];
    int32_t  pt1C;          /* +0x1C waypoint, <0 = Jack */
} M1WpT664;
typedef struct M1WpC664 {
    uint8_t   unk00[0x54];
    int32_t   step54;       /* +0x54 */
    uint8_t   unk58[4];
    float     wait5C;       /* +0x5C */
    uint8_t   unk60[0x74 - 0x60];
    M1WpT664 *t74;          /* +0x74 */
} M1WpC664;
typedef struct M1WpO664 {
    uint8_t unk00[0x30];
    void   *anim30;         /* +0x30 */
    uint8_t unk34[0x54 - 0x34];
    float   yaw54;          /* +0x54 */
    uint8_t unk58[8];
    float   pos60[4];       /* +0x60 */
    uint8_t unk70[0x88 - 0x70];
    float   spin88;         /* +0x88 */
} M1WpO664;
extern M1WpO664 *g_playerObj;
extern float     r3_points31F0E0[][4];  /* 0x0031F0E0 */
extern float     m1_frameUnits42C858;
extern float     m1_frameRate42C85C;
void   b16_PlayAnim(M1WpO664 *o, M1WpC664 *c, int k);
void   b16_SetState(M1WpO664 *o, M1WpC664 *c, int st);
int    sub_000833E0(void *anim);
float  sub_00113290(M1WpO664 *o, const float *p);
int    r3c_InFront169D30(M1WpO664 *o);      /* regarg EDI */
float *r3_GetPoint169D10(int idx);          /* regargs: idx=EAX */
float  r4_DistanceXZ(const float *a, const float *b);
int    aab_Rand(void);

/* 0x00169F30: play the turn animation (1), turning o 3 degrees per frame
   unit toward the waypoint (or Jack) until within 5 degrees; then animation
   2 for 30 frames, a spin at 22 (animation 3), and finally pick the next
   state: 4 (flag 0x40), 6 (flag 0x20 or blocked), 3 (+0x08 negative),
   arrival (within 10: flag 8, restart) or walk on (1) for 30..59 frames. */
void m1_WaypointTurn169F30(M1WpO664 *o, M1WpC664 *c)
{
    M1WpT664 *t = c->t74;
    const float *p;
    float a;

    switch (c->step54) {
    case 0:
        b16_PlayAnim(o, c, 1);
        c->step54++;
    case 1:
        if (sub_000833E0(o->anim30)) {
            b16_PlayAnim(o, c, 2);
            c->wait5C = 30.0f / m1_frameUnits42C858 * m1_frameRate42C85C;
            c->step54++;
            return;
        }
        if (t->pt1C < 0)
            p = g_playerObj->pos60;
        else
            p = r3_points31F0E0[t->pt1C];
        a = sub_00113290(o, p);
        if (a > 0.0872664675f)
            o->yaw54 = m1_frameUnits42C858 * 0.052359879f + o->yaw54;
        else if (-0.0872664675f > a)
            o->yaw54 -= m1_frameUnits42C858 * 0.052359879f;
        return;
    case 2:
        o->spin88 = 0.0f - m1_frameRate42C85C * 22.0f;
        if (sub_000833E0(o->anim30)) {
            b16_PlayAnim(o, c, 3);
            c->step54++;
        }
        return;
    case 3:
        if (!sub_000833E0(o->anim30))
            return;
        if (t->flags00 & 0x40) {
            b16_SetState(o, c, 4);
            return;
        }
        if ((t->flags00 & 0x20) || r3c_InFront169D30(o))
            break;
        if (0.0f > t->f08) {
            b16_SetState(o, c, 3);
            return;
        }
        if (10.0f > r4_DistanceXZ(o->pos60, r3_GetPoint169D10(t->pt1C))) {
            t->flags00 |= 8;
            c->step54 = 0;
            return;
        }
        b16_SetState(o, c, 1);
        c->wait5C = ((float)(aab_Rand() % 30) + 30.0f) / m1_frameUnits42C858 * m1_frameRate42C85C;
        return;
    default:
        return;
    }
    b16_SetState(o, c, 6);
}
