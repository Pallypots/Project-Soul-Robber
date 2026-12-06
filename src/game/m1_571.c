/* Area m1, file 571: start a bone-value entry in the 16 x 0x54 table at 0x0041C7C0
   (0x000CEAE0, 0x000CEBB0). Names inferred. */
#include <stdint.h>

typedef struct M1BoneEnt571 {
    uint32_t flags00;          /* +0x00, bit 0 in use */
    int32_t  count04;          /* +0x04 */
    int32_t  key08;            /* +0x08 */
    int32_t  unk0C;
    int32_t  unk10;
    float    scale14;          /* +0x14 */
    float    scale18;          /* +0x18 */
    float    f1C;
    float    rate20;           /* +0x20 */
    float    f24;
    void    *refs28;           /* +0x28 */
    int32_t  x2C;              /* +0x2C */
    int32_t  saved30[8];       /* +0x30 */
    void    *mdl50;            /* +0x50 */
} M1BoneEnt571;
/* the source description passed in EDX */
typedef struct M1BoneSrcA571 { int32_t count00; void *refs04; } M1BoneSrcA571;
typedef struct M1BoneSrcB571 { uint8_t unk00[8]; int32_t count08; float time0C; void *refs10; int32_t x14; } M1BoneSrcB571;

extern M1BoneEnt571 m1_boneEnts41C7C0[16];
void m1_BonesSaveCDB00(M1BoneEnt571 *s);      /* regargs s=EDI */
void m1_BonesClearCDBA0(M1BoneEnt571 *s);     /* regargs s=ESI */

static __forceinline int m1_BoneEntFree571(void)
{
    int i;
    for (i = 0; i < 16; i++)
        if (!(m1_boneEnts41C7C0[i].flags00 & 1))
            return i;
    return -1;
}

static __forceinline void m1_BoneEntReset571(M1BoneEnt571 *e)
{
    e->flags00 = e->count04 = e->key08 = e->unk0C = e->unk10 = 0;
    e->scale14 = e->scale18 = 1.0f;
    e->f1C = e->rate20 = e->f24 = 0.0f;
    e->refs28 = 0; e->x2C = 0; e->mdl50 = 0;
    e->saved30[0] = e->saved30[1] = e->saved30[2] = e->saved30[3] =
    e->saved30[4] = e->saved30[5] = e->saved30[6] = e->saved30[7] = 0;
}

/* 0x000CEAE0 (regargs src=EDX): take a free entry for model mdl, save and
   clear its bone values. Returns the entry index, or -1. */
int m1_BoneEntStartCEAE0(M1BoneSrcA571 *src, void *mdl)
{
    int i = m1_BoneEntFree571();
    M1BoneEnt571 *e;
    if (i < 0)
        return -1;
    e = &m1_boneEnts41C7C0[i];
    m1_BoneEntReset571(e);
    if (!src->count00 || !src->refs04)
        return -1;
    e->flags00 |= 1;
    e->count04 = src->count00;
    e->refs28 = src->refs04;
    e->mdl50 = mdl;
    e->key08 = 0;
    m1_BonesSaveCDB00(e);
    m1_BonesClearCDBA0(e);
    return i;
}

/* 0x000CEBB0 (regargs src=EDX): take a free entry for a timed blend of
   model mdl (rate 3.2 / time) and save its bone values. Returns the entry
   index, or -1. */
int m1_BoneEntBlendCEBB0(M1BoneSrcB571 *src, void *mdl)
{
    int i = m1_BoneEntFree571();
    M1BoneEnt571 *e;
    if (i < 0)
        return -1;
    e = &m1_boneEnts41C7C0[i];
    m1_BoneEntReset571(e);
    if (!src->count08)
        return -1;
    e->flags00 |= 3;
    e->count04 = src->count08;
    e->rate20 = 1.0f / src->time0C * 3.2f;
    e->refs28 = src->refs10;
    e->x2C = src->x14;
    e->mdl50 = mdl;
    e->key08 = 1;
    m1_BonesSaveCDB00(e);
    return i;
}
