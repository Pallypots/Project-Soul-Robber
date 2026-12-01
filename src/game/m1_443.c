/* Area m1, file 443: spawn a pooled effect object (0x00174FB0). Names inferred. */
#include <stdint.h>
#include "m1_fxobj.h"

extern M1FxObj *m1_fxPool3FD7D4;            /* 0x003FD7D4 free pool */
extern int32_t *m1_fxTplCount3FD7C8;        /* 0x003FD7C8 */
extern M1FxObj *m1_fxTpls3FD7CC;            /* 0x003FD7CC templates */
extern int32_t *m1_fxPoolCount3FD7D0;       /* 0x003FD7D0 */
extern void    *m1_scene42C8E4;             /* 0x0042C8E4 */
extern M1FxKind m1_fxKinds279F08[];         /* 0x00279F08 */
void  sub_00022380(M1FxObj *e, M1FxObj *tpl, void *scene);
void  r1i_UnitsAttach(void *scene, M1FxObj *e, int layer, int a, int b);
void  r1_ChildShow(M1FxObj *e, int i);
void  sub_0001EBF0(M1FxObj *e, int on);
void  sub_000F5D40(float *dst, const float *src);
void *sub_0001D960(M1FxObj *e, int kind);
void  sub_00113E60(void *c);
M1FxSlot *m1_FxSlot1D960(M1FxObj *e, int kind);
void  m1_EnemyDefaults114300(M1FxSlot *s);
void  sub_0001EB80(M1FxObj *e);

/* 0x00174FB0: spawn effect template id (0..40) from the pool: copy the template into the
   first free record, attach it to the scene, show its children, reset its velocity, place
   it at pos and rot when given, reset its two components and run the kind's init hook with
   arg. Returns the record, or 0 (record released again) when the id, template, free record
   or hook fails. Hangs while the pool is missing or a component is absent. */
M1FxObj *m1_FxSpawn174FB0(int id, const float *pos, const float *rot, int arg)
{
    M1FxObj *pool = m1_fxPool3FD7D4;
    M1FxObj *tpl;
    M1FxObj *e;
    M1FxNode *n;
    void *c;
    M1FxSlot *s;
    M1FxInit fn;
    int i;
    int k;
    volatile int *pid;
    if (!pool)
        for (;;)
            ;
    pid = &id;
    if (*pid < 0 || *pid > 0x28)
        return 0;
    for (i = 0; i < *m1_fxTplCount3FD7C8; i++)
        if (m1_fxTpls3FD7CC[i].kind08 == id)
            break;
    if (i == *m1_fxTplCount3FD7C8)
        return 0;
    tpl = &m1_fxTpls3FD7CC[i];
    for (k = 0; k < *m1_fxPoolCount3FD7D0; k++)
        if (!(pool[k].flags0C & 1))
            break;
    if (k == *m1_fxPoolCount3FD7D0)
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
    sub_0001EBF0(e, 1);
    e->vel80[0] = 0.0f;
    e->vel80[1] = 0.0f;
    e->vel80[2] = 0.0f;
    e->vel80[3] = 1.0f;
    if (pos)
        sub_000F5D40(e->pos60, pos);
    if (rot)
        sub_000F5D40(e->rot50, rot);
    c = sub_0001D960(e, 0xd);
    if (!c)
        for (;;)
            ;
    sub_00113E60(c);
    s = m1_FxSlot1D960(e, 6);
    if (!s)
        for (;;)
            ;
    m1_EnemyDefaults114300(s);
    s->link278 = 0;
    fn = m1_fxKinds279F08[e->kind08].init;
    if (fn && fn(e, s, arg))
        return e;
    e->flags0C &= ~1;
    sub_0001EB80(e);
    return 0;
}
