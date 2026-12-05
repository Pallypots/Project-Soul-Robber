/* Area b3b, group 3: helpers 0x0015Axxx-0x0016Bxxx. Names inferred. */
#include "b3b.h"

/* 0x0015A650: run the per-frame update and clear work flag 0x10000. */
void b3b_Update15A650(B3bOwner *o, B3bEnemy *e)
{
    B3bWork *w = e->work;
    b3b_Move15A3D0(o, e, w);
    w->flags40 &= ~0x10000u;
}

/* 0x0015A3D0: per-frame enemy movement: blend (or copy) the local velocity,
 * rotate it into world space (or copy it when flag 0x10 is set), follow the
 * player's height within +-yLimit unless flag 2 is set, then rescale the
 * velocity to 0.95 * speed. */
__declspec(noinline) void b3b_Move15A3D0(B3bOwner *o, B3bEnemy *e, B3bWork *w)
{
    B3bMove *m = (B3bMove *)w;
    float *v;

    if (m->flags & 1)
        sub_000F5D40(m->v14, m->v24);
    else
        r3d_Blend156100(m);
    v = e->v78;
    if (m->flags & 0x10)
        sub_000F5D40(v, m->v14);
    else
        sub_00145C90(v, o->rot20, m->v14);
    if (!(m->flags & 2)) {
        float y = b3b_player->y64 - o->y64 + m->yOffset04;
        if (y > m->yLimit08)
            y = m->yLimit08;
        else if (0.0f - m->yLimit08 > y)
            y = 0.0f - m->yLimit08;
        e->v78[1] = y;
    }
    sub_00145CD0(v, v, o->speedE8 * 0.95f);
}
