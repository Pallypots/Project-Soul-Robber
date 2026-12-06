/* Area r2, file 11: grab-state handler. Names inferred. */
#include <stdint.h>

typedef struct R2GrabOwn11 { uint8_t unk00[0x30]; void *anim30; } R2GrabOwn11;
typedef struct R2GrabLnk11 { uint8_t unk00[4]; uint32_t flags04; uint8_t unk08[0x20]; int32_t next28; uint8_t unk2C[0x28]; float yaw54; } R2GrabLnk11;
typedef struct R2Grab11 {
    uint8_t unk00[0x4C];
    uint32_t flags4C;
    uint8_t unk50[8];
    int32_t step58;
    uint8_t unk5C[0xC];
    float t68;
    uint8_t unk6C[8];
    float wait74;
    uint8_t unk78[0x84];
    float angFC;
    uint8_t unk100[0x178];
    R2GrabLnk11 *link278;
} R2Grab11;
typedef int (*R2GrabTest11)(R2GrabOwn11 *own, R2Grab11 *o, const float *range);

extern R2GrabTest11 r2_fn31B0C4[];          /* 0x0031B0C4 */
extern const float  r2_vec279598[];         /* 0x00279598 */
extern const float  m1_checkTbl2795A8[];    /* 0x002795A8 */
extern float        a50_frameUnits;         /* 0x0042C858 */
extern float        a50_frameSeconds;       /* 0x0042C85C */
extern float        b10_f3F7504;            /* 0x003F7504 */

float sub_001A3F30(float x);
void  sub_00113040(R2GrabOwn11 *own, R2Grab11 *o, int state);
int   sub_000833E0(void *anim);
int   r2_GetHitKind(R2Grab11 *o, int *out);   /* o=ECX out=EDX */
void  sub_00113480(R2Grab11 *o, int a);

/* 0x11C620: step 0: when the owner's animation is idle pick the next state (3 or 0xF
   from the two range tests, else the hit kind, else 5 with a wait of 120 frames when
   flag 0x100 is set), arm the 240-frame timer for flag 0x100, clear it, set flag 0x10,
   release node 2 and switch state; while animating, slide the angle and the link's yaw
   at two fixed rates inside two time/angle windows. Step 1: after 100 frames pick 3,
   4, 5 (wait cleared) or the link's next state, set flag 0x10 and switch. Stack args
   (own o); calls 0x11B0D0 with o=ECX out=EDX. */
void r2_GrabStep11C620(R2GrabOwn11 *own, R2Grab11 *o)
{
    R2GrabLnk11 *l = o->link278;
    int st;
    float k, r;
    switch (o->step58) {
    case 0:
        if (sub_000833E0(own->anim30)) {
            if (r2_fn31B0C4[0](own, o, r2_vec279598)) st = 3;
            else if (r2_fn31B0C4[1](own, o, m1_checkTbl2795A8)) st = 0xF;
            else if (r2_GetHitKind(o, &st) == 0) {
                st = 5;
                if (o->flags4C & 0x100) o->wait74 = 120.0f / a50_frameUnits * a50_frameSeconds;
                else                    o->wait74 = 0.0f;
            }
            if (o->flags4C & 0x100) b10_f3F7504 = 240.0f / a50_frameUnits * a50_frameSeconds;
            o->flags4C = (o->flags4C & ~0x100u) | 0x10;
            sub_00113480(o, 2);
            sub_00113040(own, o, st);
            return;
        }
        k = 1.0f / a50_frameUnits;
        if (o->t68 >= k * 48.0f * a50_frameSeconds && k * 70.0f * a50_frameSeconds >= o->t68
            && ((o->angFC >= 0.17453294f && 3.1415927f >= o->angFC)
                || (o->angFC >= -3.1415927f && -1.5707964f >= o->angFC)))
            r = 0.040142573f;
        else if (o->t68 >= k * 134.0f * a50_frameSeconds && k * 150.0f * a50_frameSeconds >= o->t68
                 && o->angFC >= -3.1415927f && -0.17453294f >= o->angFC)
            r = -0.017453292f;
        else
            return;
        l->yaw54 = a50_frameUnits * r + l->yaw54;
        o->angFC = o->angFC - a50_frameUnits * r;
        return;
    case 1:
        if (o->t68 > 100.0f / a50_frameUnits * a50_frameSeconds) {
            sub_001A3F30(o->angFC);
            if (r2_fn31B0C4[0](own, o, r2_vec279598)) st = 3;
            else if (l->flags04 & 0x40) st = 4;
            else if (l->flags04 & 0x10) { o->wait74 = 0.0f; st = 5; }
            else st = o->link278->next28;
            o->flags4C |= 0x10;
            sub_00113040(own, o, st);
        }
        return;
    }
}
