/* Area m1, file 483: Jack's character setup (0x000BCCA0). Names inferred. */
#include "oogie.h"
#include "m1_jack.h"

/* 0x000BCCA0: reset Jack's modes, store the model and its two work buffers, start
   both camera controllers with the normal limit sets, pick the live swing limits for
   the game mode (inlined 0xBC1D0 with on=1), prepare the bones and the per-frame
   state, then attach the model in pose 3. */
void m1_JackInit0BCCA0(void *a, void *b, M1JackNode *node)
{
    int i;
    float x, y, z;
    M1JackPart *volatile pv;
    M1JackPart *p;
    float *const *t;
    volatile int kv = 4;
    int k;
    m1_jackModes41FF98[0] = 0;
    m1_jackModes41FF98[1] = 0;
    m1_jackState420078[0] = 0;
    m1_jackState420078[1] = 0;
    m1_jackRes420E90.a00 = a;
    m1_jackRes420E90.b04 = b;
    m1_jackRes420E90.node08 = node;
    m1_jackRes420E90.i0C = 0;
    m1_jackRes420E90.cap30 = 5;
    m1_jackRes420E90.n34 = 0;
    m1_jackRes420E90.i38 = 0;
    m1_jackRes420E90.i3C = 0;
    m1_jackRes420E90.buf40 = (int32_t *)sub_00053AB0(0x14, 0, 0x682);
    if (m1_jackRes420E90.buf40) {
        m1_jackRes420E90.buf40[0] = 0;
        m1_jackRes420E90.buf40[1] = 0;
        m1_jackRes420E90.buf40[2] = 0;
        m1_jackRes420E90.buf40[3] = 0;
        m1_jackRes420E90.buf40[4] = 0;
    }
    m1_jackRes420E90.cap50 = 0x3C;
    m1_jackRes420E90.n54 = 0;
    m1_jackRes420E90.i58 = 0;
    m1_jackRes420E90.i5C = 0;
    m1_jackRes420E90.buf60 = (int32_t *)sub_00053AB0(0xF0, 0, 0x682);
    if (m1_jackRes420E90.buf60)
        for (i = 0; i < 0x3C; i++)
            m1_jackRes420E90.buf60[i] = 0;
    for (i = 0, t = m1_camSets2E68A0; i < 2; i++, t++)
        r1e_TrailInit(&m1_jackCams41FF04[i], m1_jackRes420E90.node08->part20, *t);
    m1_jackCams41FF04[0].flags30 |= 4;
    if (m1_gameMode41FF94 == 0) {
        m1_camLim2E6850[3] = 0.261799395f; x = 0.174532935f; y = -0.174532935f; z = -0.261799395f;
    } else {
        m1_camLim2E6850[3] = 1.04719758f; x = 0.698131740f; y = -0.698131740f; z = -1.04719758f;
    }
    m1_camLim2E6850[1] = x; m1_camLim2E6850[2] = y; m1_camLim2E6850[4] = z;
    m1_camLim2E6850[6] = x; m1_camLim2E6850[7] = y;
    m1_camLim2E6850[8] = x; m1_camLim2E6850[9] = y;
    m1_jackCams41FF04[1].lim38 = &m1_camLim2E6850[5];
    m1_jackCams41FF04[0].lim38 = &m1_camLim2E6850[0];
    m1_BoneEntsInitCE880();
    sub_000CEF60();
    k = kv;
    for (p = m1_jackRes420E90.node08->part20; p->kind8C != k; ) {
        p = p->next80;
        if (!p)
            break;
    }
    pv = p;
    sub_000D3260(&g_stats);
    sub_000CF6E0(&g_stats);
    m1_jackFlags420010 |= 2;
    node->iF0 = 2;
    node->iD0 = 3;
    node->flags0C &= ~0xC0u;
    node->iF4 = 1;
    node->i11C = 1;
    node->i120 = 1;
    aab_Show1B3A0(node);
    sub_000CA400(&g_stats);
}
