/* Area m1, file 641: turn-to-face hit check (0x00111AD0). Names inferred. */
#include <stdint.h>

typedef struct M1Obj641 { uint8_t unk00[0x54]; float yaw54; uint8_t unk58[8]; float pos60[4]; } M1Obj641;
typedef struct M1Link641 { uint8_t unk00[0x40]; M1Obj641 *owner40; } M1Link641;
typedef struct M1St641 { uint8_t unk00[0xD0]; int32_t stateD0; } M1St641;
typedef struct M1Msg641 { int32_t kind00; uint8_t unk04[0x0C]; float pos10[4]; } M1Msg641;
extern M1Obj641 *g_playerObj;           /* 0x00420E98 */
extern float     m1_faceArc31A12C;      /* 0x0031A12C */
void *m1_EnemySlot1D960(void *o, int kind);
/* 0x10A140 reads its target point in EAX (and the turning object in ESI);
   written here as an ordinary parameter. */
float sub_0010A140(const float *target);
float sub_001A3F30(float x);            /* fabsf, x87 return */
void  sub_000C75E0(M1Obj641 *o);
void  sub_000F3D10(M1Obj641 *o, void *st, int v);
/* aliases of 0x0001D960 / 0x000F3D10: keep the two copies of the state change apart */
void *m1_EnemyHooks1D960(void *o, int kind);
void  sub_000F3D10b(M1Obj641 *o, void *st, int v);

/* 0x00111AD0: message check for o: for hit kinds 1-3, 5, 34 and 35 from
   behind (the player more than 90 degrees off o's facing), or kind 32 from a
   point outside o's facing arc (then 0x000C75E0), switch o's owner to state
   0x10 unless it is already in state 1. Returns 1 when it reacted. */
int m1_FaceCheck111AD0(M1Obj641 *o, M1Msg641 *m)
{
    M1Link641 *c;
    M1St641 *st;
    M1Obj641 *t;
    float a;

    if (!o)
        for (;;) ;
    c = (M1Link641 *)m1_EnemySlot1D960(o, 0xD);
    st = (M1St641 *)m1_EnemySlot1D960(c->owner40, 5);
    switch (m->kind00) {
    case 1: case 2: case 3: case 5: case 34: case 35:
        a = sub_0010A140(g_playerObj->pos60);
        if (!(sub_001A3F30(a) >= 1.57079637f))
            return 0;
        if (st->stateD0 != 1) {
            t = c->owner40;
            if (!t)
                for (;;) ;
            sub_000F3D10(t, m1_EnemySlot1D960(t, 5), 0x10);
        }
        return 1;

    case 32:
        a = sub_0010A140(m->pos10) - c->owner40->yaw54;
        while (a > 3.14159274f)
            a -= 6.28318548f;
        while (-3.14159274f > a)
            a += 6.28318548f;
        if (!(sub_001A3F30(a) >= m1_faceArc31A12C))
            return 0;
        sub_000C75E0(o);
        if (st->stateD0 != 1) {
            t = c->owner40;
            if (!t)
                for (;;) ;
            sub_000F3D10b(t, m1_EnemyHooks1D960(t, 5), 0x10);
        }
        return 1;

    default:
        return 0;
    }
}
