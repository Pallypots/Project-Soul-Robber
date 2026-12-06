/* Area m1, file 544: shard-boss unit spawn (0x112020). Names inferred. */
#include <stdint.h>
#include "m1_unit.h"

extern M1Slot112 *b10_obj3F6160;   /* 0x003F6160 slot pool */
extern void *m1_scene42C8E4;
extern uint8_t m1_snd3E1270[];
extern void *m1_hold3F6158, *m1_hold3F615C;

int   m1_PoolCount0F30E0(int kind);
void  sub_0001D8B0(void *link, int k);
void  m1_ObjAddFx01D8D0(void *o, void *link);
void  sub_0001E9B0(void *scene, void *o, int a, int b, int c);
void  sub_0001EBF0(void *o, int k);
void  m1_UnitSetup10FA80(M1Unit518 *o);
void  sub_000F5D40(void *dst, const void *src);
void *m1_SpawnKindED630(int a, int b, const void *c, const void *d, int e);
void  m1_ShardInit111EB0(void *o, M1Unit518 *c);
M1Unit518 *sub_000F37B0(int k, int a, int b, int c);
void  sub_001B2020(void *a, void *chan);
float *sub_0001D960(M1Unit518 *o, int link);
void  sub_0001D700(M1Unit518 *o);
void  sub_000192B0(void *list, M1Unit518 *o);

/* 0x00112020: take a free slot, link unit o to it, place it at pos/dir, spawn its
   shard (0xED630 kind 3/0xB), create the five parts for kind 1, 14 or 15, link the
   partner and parts to the model, then size o and its partner from the slot size.
   Regargs at calls: 0x10FA80 o=EAX; 0x111EB0 o=ESI c=EBX. */
M1Unit518 *m1_ShardSpawn112020(M1Unit518 *o, const float *pos, const float *dir)
{
    int i;
    M1Slot112 *s;
    void *fx;
    M1Mdl112 *m;
    M1Unit518 *p;
    float *r;
    float sz;

    {
        M1Unit518 *volatile q = o;   /* hang if no unit */
        while (q == 0)
            ;
    }
    for (i = 0; i < m1_PoolCount0F30E0(1); i++)
        if (b10_obj3F6160[i].used4C == 0)
            break;
    s = &b10_obj3F6160[i];
    sub_0001D8B0(s->link00, 5);
    m1_ObjAddFx01D8D0(o, s->link00);
    sub_0001D8B0(s->link10, 0xD);
    m1_ObjAddFx01D8D0(o, s->link10);
    sub_0001E9B0(m1_scene42C8E4, o, 0xC, 5, 0x11);
    sub_0001EBF0(o, 1);
    m1_UnitSetup10FA80(o);
    if (pos)
        sub_000F5D40(o->rowB60, pos);
    if (dir)
        sub_000F5D40(o->rowA50, dir);
    fx = m1_SpawnKindED630(3, 0xB, 0, 0, 0);
    sub_0001D8B0(s->link8C, 0xD);
    m1_ObjAddFx01D8D0(fx, s->link8C);
    m1_ShardInit111EB0(fx, o);
    switch (o->kind08) {
    case 1:
        s->partE8[0] = sub_000F37B0(0x10, 0, 0, 0);
        s->partE8[1] = sub_000F37B0(0x11, 0, 0, 0);
        s->partE8[2] = sub_000F37B0(0x12, 0, 0, 0);
        s->partE8[3] = sub_000F37B0(0x13, 0, 0, 0);
        s->partE8[4] = sub_000F37B0(0x14, 0, 0, 0);
        break;
    case 14:
        s->partE8[0] = sub_000F37B0(0x16, 0, 0, 0);
        s->partE8[1] = sub_000F37B0(0x17, 0, 0, 0);
        s->partE8[2] = sub_000F37B0(0x18, 0, 0, 0);
        s->partE8[3] = sub_000F37B0(0x19, 0, 0, 0);
        s->partE8[4] = sub_000F37B0(0x1A, 0, 0, 0);
        break;
    case 15:
        s->partE8[0] = sub_000F37B0(0x1C, 0, 0, 0);
        s->partE8[1] = sub_000F37B0(0x1D, 0, 0, 0);
        s->partE8[2] = sub_000F37B0(0x1E, 0, 0, 0);
        s->partE8[3] = sub_000F37B0(0x1F, 0, 0, 0);
        s->partE8[4] = sub_000F37B0(0x20, 0, 0, 0);
        break;
    }
    m = o->mdl20;
    sub_001B2020(m->baseC4 + 0x600, s->partnerC8->mdl20);
    sub_001B2020(m->baseC4 + 0x1380, s->partE8[0]->mdl20);
    sub_001B2020(m->baseC4 + 0x480, s->partE8[1]->mdl20);
    sub_001B2020(m->baseC4 + 0x480, s->partE8[2]->mdl20);
    sub_001B2020(m->baseC4 + 0x480, s->partE8[3]->mdl20);
    sub_001B2020(m->baseC4 + 0x480, s->partE8[4]->mdl20);
    sub_0001EBF0(s->partnerC8, 3);
    sub_0001EBF0(s->partE8[0], 1);
    sub_0001EBF0(s->partE8[1], 3);
    sub_0001EBF0(s->partE8[2], 3);
    sub_0001EBF0(s->partE8[3], 3);
    sub_0001EBF0(s->partE8[4], 3);

    sz = s->sizeD8;
    r = sub_0001D960(o, 0xD);
    o->scale70[2] = sz;
    o->scale70[1] = sz;
    o->scale70[0] = sz;
    o->fB0 = sz * 23.9f;
    o->fB4 = sz * -30.0f;
    o->fA4 = sz * 0.0f;
    o->fE8 = sz * 27.9f;
    o->fDC = sz * -32.0f;
    o->fFC = sz * -15.0f;
    r[6] = sz * -20.0f;
    r[7] = sz * -33.0f;

    sz = s->sizeD8;
    p = s->partnerC8;
    {
        M1Unit518 *volatile q = p;   /* hang if no partner */
        while (q == 0)
            ;
    }
    r = sub_0001D960(p, 0xD);
    p->fB0 = sz * 6.5f;
    p->scale70[2] = sz;
    p->scale70[1] = sz;
    p->scale70[0] = sz;
    p->fB4 = sz * -50.0f;
    p->fA4 = sz * 0.0f;
    r[6] = sz * 0.0f;
    sub_0001D700(o);
    sub_000192B0(m1_snd3E1270, o);
    m1_hold3F6158 = 0;
    m1_hold3F615C = 0;
    return o;
}
