/* Area m1, file 449: spawn a pooled enemy (0x00114460). Names inferred. */
#include <stdint.h>
#include <intrin.h>
#include "m1_fxobj.h"

extern M1FxObj *m1_lvlB3F74FC;              /* 0x003F74FC free enemy records */
extern int32_t *m1_lvlRes3F74F0;            /* 0x003F74F0 template count */
extern M1FxObj *m1_lvlA3F74F4;              /* 0x003F74F4 templates */
extern int32_t *m1_g3F74F8;                 /* 0x003F74F8 pool count */
extern uint32_t m1_maxN3F6168;              /* 0x003F6168 AI block size */
extern void    *m1_scene42C8E4;             /* 0x0042C8E4 */
extern M1EnemyKind m1_enemyKinds279338[];   /* 0x00279338 */
void  sub_00022380(M1FxObj *e, M1FxObj *tpl, void *scene);
void  r1i_UnitsAttach(void *scene, M1FxObj *e, int layer, int a, int b);
void  r1_ChildShow(M1FxObj *e, int i);
void  sub_000F5D40(float *dst, const float *src);
M1EnemyHooks *m1_EnemyHooks1D960(M1FxObj *e, int kind);
M1EnemySlot *m1_EnemySlot1D960(M1FxObj *e, int kind);
void  sub_000EE270(M1EnemyHooks *c);
void  sub_00113E00(void);
void  m1_ActorTick112970(void);
void  r2c_RunHandler(void);
void  m1_EnemyDefaults114300(M1EnemySlot *s);
void  sub_0001EB80(M1FxObj *e);

/* 0x00114460: spawn enemy template id (0..17) into the first free pooled record: copy,
   attach, show children, reset velocity, place it at pos and rot when given, install the
   enemy tick/step/hit hooks, reset its AI slot and clear the AI block, then run the kind's
   init hook with arg. Returns the record, or 0 (released again) on failure. Hangs while
   the pool is missing or a component is absent. */
M1FxObj *m1_EnemySpawn114460(int id, const float *pos, const float *rot, int arg)
{
    M1FxObj *pool = m1_lvlB3F74FC;
    M1FxObj *tpl;
    M1FxObj *e;
    M1FxNode *n;
    M1EnemyHooks *c;
    M1EnemySlot *s;
    M1EnemyInit fn;
    uint32_t sz;
    int i;
    int k;
    volatile int *pid;
    if (!pool)
        for (;;)
            ;
    pid = &id;
    if (*pid < 0 || *pid > 0x11)
        return 0;
    for (i = 0; i < *m1_lvlRes3F74F0; i++)
        if (m1_lvlA3F74F4[i].kind08 == id)
            break;
    if (i == *m1_lvlRes3F74F0)
        return 0;
    tpl = &m1_lvlA3F74F4[i];
    for (k = 0; k < *m1_g3F74F8; k++)
        if (!(pool[k].flags0C & 1))
            break;
    if (k == *m1_g3F74F8)
        return 0;
    e = &pool[k];
    sub_00022380(e, tpl, m1_scene42C8E4);
    r1i_UnitsAttach(m1_scene42C8E4, e, e->layer14C, 5, 0x11);
    n = e->child3C;
    if (n) {
        i = 0;
        do {
            r1_ChildShow(e, i);
            n = n->next3C;
            i++;
        } while (n);
    }
    e->state10 = 0;
    e->vel80[0] = 0.0f;
    e->vel80[1] = 0.0f;
    e->vel80[2] = 0.0f;
    e->vel80[3] = 1.0f;
    if (pos)
        sub_000F5D40(e->pos60, pos);
    if (rot)
        sub_000F5D40(e->rot50, rot);
    c = m1_EnemyHooks1D960(e, 0xd);
    if (!c)
        for (;;)
            ;
    sub_000EE270(c);
    c->tick24 = sub_00113E00;
    c->step28 = m1_ActorTick112970;
    c->hit2C = r2c_RunHandler;
    s = m1_EnemySlot1D960(e, 4);
    if (!s)
        for (;;)
            ;
    m1_EnemyDefaults114300(s);
    sz = m1_maxN3F6168;
    __stosd((unsigned long *)s->ai278, 0, sz >> 2);
    __stosb(s->ai278 + (sz >> 2) * 4, 0, sz & 3);
    fn = m1_enemyKinds279338[e->kind08].init;
    if (fn && fn(e, s, arg))
        return e;
    e->flags0C &= ~1;
    sub_0001EB80(e);
    return 0;
}
