/* Area afc: body idle chatter pick (0x000FBB00). Names inferred. */
#include "afc.h"

extern uint8_t *aab_player;                   /* 0x00420E98 */
extern const int8_t afc_sayNear319018[16], afc_sayMid319028[16], afc_sayFar319038[16];
extern const int8_t afc_sayNearB319048[16], afc_sayMidB319058[16], afc_sayFarB319068[16];
float   r4_DistanceXZ(const float *a, const float *b);   /* 0x001B2770, x87 return */
int16_t sub_000F69C0(void);
int     r2c_CountA6(AfcPart *p);
int     r2c_CountState6C(AfcPart *p);
void    afc_BodySetState(int state);

/* 0x000FBB00: pick the body's next idle state from its distance to the
   player: now and then (state count non-zero, 1 in 6) state 0x1C when far
   and nothing is pending; within 50 units state 9 when two are pending,
   else a random near entry; within 100 units a random mid entry (two
   pending: tables of 10 / 8); farther a random far entry. The B tables are
   used when 0xF69C0 reports the alternate set. Also m1_PlIdleC0FBB00. */
void afc_BodyIdlePick0FBB00(void)
{
    AfcPart **pp;
    float d;
    uint32_t r;
    int16_t alt;
    int n;

    pp = &afc_body->part8C;
    d = r4_DistanceXZ((float *)((uint8_t *)*pp + 0x60), (float *)(aab_player + 0x60));
    r = sub_001C7EE1() & 0xF;
    alt = sub_000F69C0();
    n = r2c_CountA6(*pp);
    if (r2c_CountState6C(*pp) && sub_001C7EE1() % 6 == 0 && d > 50.0f && n == 0) {
        afc_BodySetState(0x1C);
        return;
    }
    if (d <= 50.0f) {
        if (n == 2)
            afc_BodySetState((int8_t)9);
        else if (alt)
            afc_BodySetState(afc_sayNearB319048[r]);
        else
            afc_BodySetState(afc_sayNear319018[r]);
        return;
    }
    if (d <= 100.0f) {
        if (n == 2) {
            if (alt) {
                uint32_t volatile ten = 10;   /* keeps the div (cl would use a reciprocal) */
                afc_BodySetState(afc_sayMidB319058[r % ten]);
            }
            else
                afc_BodySetState(afc_sayMid319028[r & 7]);
        } else {
            if (alt)
                afc_BodySetState(afc_sayMidB319058[r]);
            else
                afc_BodySetState(afc_sayMid319028[r]);
        }
        return;
    }
    if (alt)
        afc_BodySetState(afc_sayFarB319068[r]);
    else
        afc_BodySetState(afc_sayFar319038[r]);
}
