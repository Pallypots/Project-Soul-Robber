/* Area m1, file 400: throw at the player by stage entry kind. Names inferred. */
#include "m1_enemy.h"
#include "m1_aim.h"

void         *sub_0001D960(M1Actor *o, int kind);              /* component of an actor; 5 = AI */
int32_t       sub_000E3C40(int32_t id);
M1StageEntry *sub_000E0C30(int32_t id, int32_t a, int32_t k, int32_t b);
void          m1_TgtInfo0C4250(void *stats, float *a, float *b);
int32_t       sub_000EEB90(M1Actor *o, int32_t flag, M1AimReq *req, float *tgt);
void          sub_001AD9F0(float *d, const float *a, const float *b);   /* d = a - b */
int32_t       sub_000D3BF0(void *stats, M1Actor *o, int32_t n, const float *tgt, const float *dir);
extern uint8_t m1_stats41FEC0[];

/* 0x107220: look up the stage entry of the actor's AI (component 5): kind 5 throws with
   flag 1 and count 3, kind 0x20 with flag 0 and count 2, anything else does nothing. With the
   launch range from 0xC4250, ask 0xEEB90 for a target; when it answers 1, launch (0xD3BF0)
   along the direction from the actor to the player. The actor comes in ESI; written as an
   ordinary parameter. */
void m1_ThrowAtPlayer107220(M1Actor *o)
{
    float a[4], b[4], d[4], tgt[4];
    M1AimReq req;
    M1EnemyAi *e;
    M1StageEntry *s;
    int32_t volatile flag, n;   /* volatile: cl would compute the two picks arithmetically instead of storing 1/3 and 0/2 */
    sub_0001D960(o, 13);
    e = (M1EnemyAi *)sub_0001D960(o, 5);
    s = sub_000E0C30(e->animId, 0, sub_000E3C40(e->animId), 0);
    if (!s)
        return;
    if (s->kind == 5) {
        flag = 1;
        n = 3;
    } else if (s->kind == 0x20) {
        flag = 0;
        n = 2;
    } else {
        return;
    }
    m1_TgtInfo0C4250(m1_stats41FEC0, a, b);
    req.range[0] = b[0];
    req.range[1] = b[1];
    if (sub_000EEB90(o, flag, &req, tgt) != 1)
        return;
    sub_001AD9F0(d, g_playerObj->pos, o->pos);
    d[3] = 1.0f;
    sub_000D3BF0(m1_stats41FEC0, o, n, tgt, d);
}
