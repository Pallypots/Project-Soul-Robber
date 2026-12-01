/* Area r4g, group 12: skinned mesh draw (0x001B8A50). Names inferred. */
#include <stdint.h>
#include "r4g_skin.h"

extern int32_t r4_g40F324;                      /* 0x0040F324 current texture */
extern float  *r4_g40F208;                      /* 0x0040F208 current light */
extern uint8_t r4g_cmd378178[];                 /* 0x00378178 */
void      r4b_NodeCApplyMats(void *nodes);
void      m1_NodeMats1B86B0(R4gSkinMesh *m);
uint32_t *r4_Set40F324(uint32_t *p, int tex);
uint32_t *r4_Select40F208(uint32_t *p, float *light);
void      sub_000F5D40(float *dst, const float *src);
uint32_t *r4g_VertPacketBuild(uint32_t *pk, int32_t *count, void *verts, void *index, int a5, float *light, int *outCount, int one);
uint32_t *r4b_CmdEmitMatrix(void *cmd, uint32_t *p);
uint32_t *r4b_CmdEmit3(uint32_t *p, uint32_t *a, uint32_t *b, int alpha);
void      r4g_PassDraw1A2B70(uint32_t *pk, float *color, int count, int pass);

/* 0x001B8A50: draw a skinned mesh into packet buffer pk: apply its node matrices, and when
   it has a light and 1-500 vertices, bind its texture and light, write the colour and
   blend set-up, build the vertex packet chain (0x001B8900) behind a jump tag, emit the
   matrix command and, when vertices were written, the three extra colour passes. Returns
   the new buffer end. */
uint32_t *r4g_SkinDraw1B8A50(uint32_t *pk, R4gSkinMesh *m)
{
    float v[4];
    uint32_t *volatile p;
    volatile int32_t *pn;
    uint32_t *volatile s;
    uint32_t *chain;
    uint32_t *end;
    int count;
    v[0] = 0.0f;
    v[1] = 1.0f;
    v[2] = 1.0f;
    v[3] = 0.0f;
    if (m->nodesC0 && !m->hiddenB4)
        r4b_NodeCApplyMats(m->nodesC0);
    m1_NodeMats1B86B0(m);
    p = pk;
    if (!m->lightD0)
        return p;
    v[0] = 0.0f - m->lightD0[0];
    v[1] = 0.0f - m->lightD0[1] + 0.899999976f;
    v[2] = 0.0f - m->lightD0[2];
    v[3] = m->lightD0[3];
    pn = &m->vertCountF4;
    if (*pn <= 0 || *pn > 500)
        return pk;
    if (m->texCC && r4_g40F324 != m->texCC)
        p = r4_Set40F324(p, m->texCC);
    if (r4_g40F208 != m->lightD0)
        p = r4_Select40F208(p, m->lightD0);
    p[0] = 0x10000000;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0x11000000;
    p += 4;
    p[0] = 0x10000001;
    p[1] = 0;
    p[2] = 0x1000101;
    p[3] = 0x6c010019;
    p += 4;
    sub_000F5D40((float *)p, m->colorD8);
    p[4] = 0x10000002;
    p[5] = 0;
    p[6] = 0;
    p[7] = 0x50000002;
    p += 4;
    p[4] = 0x8001;
    p[5] = 0x10004000;
    p[6] = 0xe;
    p[7] = 0;
    p += 4;
    p += 4;
    p[0] = m->blendE8;
    p[1] = m->blendEC;
    p[2] = 0x42;
    p[3] = 0;
    s = p + 4;
    chain = s + 4;
    end = r4g_VertPacketBuild(chain, &m->vertCountF4, m->verts40, m->index100, 0, v, &count, 1);
    s[0] = 0x20000000;
    s[1] = (uint32_t)(uintptr_t)end & 0x0FFFFFFF; /* XBOX32: packet physical address (32-bit GPU word) */
    s[2] = 0;
    s[3] = 0;
    p = r4b_CmdEmitMatrix(r4g_cmd378178, end);
    if (count <= 0)
        return p;
    p = r4b_CmdEmit3(p, chain, chain, (int)(unsigned int)m->alphaE4);
    r4g_PassDraw1A2B70(chain, m->colorD8, count, 1);
    r4g_PassDraw1A2B70(chain, m->colorD8, count, 2);
    r4g_PassDraw1A2B70(chain, m->colorD8, count, 3);
    return p;
}
