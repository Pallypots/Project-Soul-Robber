/* Area m1, file 464: enemy spawner release (0x00134DB0). Names inferred. */
#include <stdint.h>
#include "m1_spawner.h"

typedef struct M1SpawnTarget { uint8_t unk00[0x60]; float pos60[4]; } M1SpawnTarget;

extern M1SpawnTarget *g_playerObj;             /* 0x00420E98 */
int   r2_CountKinds0E(void);
int   m1_SpawnSpot131420(M1SpawnerHost *h, float *out);   /* regargs: h=EAX out=ECX */
void  rbj_VecSub(float *out, const float *a, const float *b);
float rfl_AngleFromZ(const float *v);
void *m1_SpawnKindED630(int kind, int id, const float *pos, const float *rot, int z);
void  sub_000EDF30(void *e, int i, int v);
void  r2d_ObjSyncHeight(void *e);

/* 0x00134DB0: release one enemy from spawner h while fewer than its maximum are alive.
   The kind follows the spawner's state: in wave mode by unlocked tiers and spawns left
   (big kind 14 early, then kinds 8/11), else by its life (kind 8 above half, 11 above a
   quarter, 14 below). The enemy faces the player from the spawn spot; a finished wave
   restarts with 19 less the count alive. Returns 1 when spawned. Hangs if the spawn fails. */
int m1_SpawnerRelease134DB0(void *o, M1SpawnerHost *h)
{
    float rot[4];
    float at[4];
    float d[4];
    M1SpawnerRig *r = h->rig278;
    int alive;
    int id;
    volatile int kind;
    volatile int b;
    volatile int c;
    volatile uint32_t *pf;
    uint32_t f;
    float k;
    void *e;
    if ((r->flags0C & 1) && r->left190 <= 0)
        return 0;
    alive = r2_CountKinds0E();
    if (alive >= r->max18C)
        return 0;
    f = r->flags0C;
    if (f & 1) {
        pf = &r->flags0C;
        if ((*pf & 0x100000) && (*pf & 0x200000) && (*pf & 0x400000)) {
            if (r->left190 <= 3)
                goto big;
            if (r->left190 <= 5) {
                kind = 8;
                goto bigsize;
            }
            id = 0;
            c = 1;
            if (r->rounds194 >= 3) {
                kind = 0xb;
                b = 0;
            } else {
                kind = 8;
                b = 1;
            }
        } else {
            b = 1;
            id = 0;
            kind = 0xa;
            c = b;
        }
    } else {
        k = h->life274 / h->lifeMax270;
        if (k > 0.5f) {
            b = 1;
            id = 0;
            kind = 8;
            c = b;
        } else if (k > 0.25f) {
            id = 0;
            kind = 0xb;
            b = 0;
            c = 1;
        } else {
        big:
            kind = 0xb;
        bigsize:
            b = 3;
            id = 0xe;
            c = b;
        }
    }
    if (!m1_SpawnSpot131420(h, at))
        return 0;
    rot[0] = 0.0f;
    rot[1] = 0.0f;
    rot[2] = 0.0f;
    rot[3] = 1.0f;
    rbj_VecSub(d, at, g_playerObj->pos60);
    rot[1] = rfl_AngleFromZ(d);
    e = m1_SpawnKindED630(2, id, at, rot, kind);
    if (!e)
        for (;;)
            ;
    r->left190--;
    sub_000EDF30(e, 0, b);
    sub_000EDF30(e, 1, c);
    r2d_ObjSyncHeight(e);
    if (!(r->flags0C & 1) && r->left190 <= 0) {
        r->left190 = 0x13 - alive;
        r->rounds194 = 0;
    }
    return 1;
}
