/* Area m1, file 580: attach an item to another object's joint (0x0018A300). Names inferred. */
#include <stdint.h>

typedef struct M1Hook580 { uint8_t unk00[4]; void *owner04; } M1Hook580;
typedef struct M1Slot580 { uint8_t unk00[0x74]; M1Hook580 *hook74; } M1Slot580;
typedef struct M1Host580 { uint8_t unk00[0x20]; void *node20; } M1Host580;
typedef struct M1Item580 {
    uint8_t  unk00[8];
    int32_t  kind08;             /* +0x08 */
    uint32_t flags0C;            /* +0x0C */
    uint8_t  unk10[0x10];
    void    *node20;             /* +0x20 */
    uint8_t  unk24[0x50 - 0x24];
    float    rot50[4];           /* +0x50 */
    float    pos60[4];           /* +0x60 */
    float    scale70[4];         /* +0x70 */
} M1Item580;

extern float m1_kindScale32C510[];
M1Slot580 *sub_0001D960(M1Item580 *o, int id);
void *sub_0001D0F0(M1Host580 *o, int joint);
void  r4_NodeDetach(void *node);
void  r4_NodeAttach(void *parent, void *node);
void  r1b_RecHideAll(M1Item580 *o);
void  m1_EnemyScale18A280(float s, M1Slot580 *st, M1Item580 *o);   /* regargs: s=XMM0 st=ECX o=EAX */
void  r3c_SetMode189DA0(M1Item580 *o, M1Slot580 *st, int mode);

/* 0x0018A300: for an item of kind 1..3 or 0x1B, hang it on joint `joint` of
   host (which must have a node): record the host in the item's slot 7 hook,
   move the item's node under the joint, reset its local frame to unit scale
   at the origin with the kind's height offset, hide it, clear flags 0xE0,
   resize it and set mode 0. */
void m1_AttachToJoint18A300(M1Item580 *o, M1Host580 *host, int joint)
{
    M1Slot580 *sl;
    void *j;
    int k;

    if (!o)
        return;
    k = o->kind08;
    if ((k < 1 || k > 3) && k != 0x1B)
        return;
    if (!host || !host->node20 || joint < 0)
        return;
    sl = sub_0001D960(o, 7);
    if (!sl) for (;;) ;
    sl->hook74->owner04 = host;
    j = sub_0001D0F0(host, joint);
    if (!j) for (;;) ;
    r4_NodeDetach(o->node20);
    r4_NodeAttach(j, o->node20);
    o->scale70[0] = o->scale70[1] = o->scale70[2] = 1.0f;
    o->scale70[3] = 0.0f;
    o->rot50[0] = o->rot50[1] = o->rot50[2] = 0.0f;
    o->rot50[3] = 1.0f;
    o->pos60[0] = o->pos60[1] = o->pos60[2] = 0.0f;
    o->pos60[3] = 1.0f;
    o->pos60[2] = m1_kindScale32C510[o->kind08 == 2 ? 1 : (o->kind08 == 3 ? 2 : 0)];
    r1b_RecHideAll(o);
    o->flags0C &= ~0xE0;
    m1_EnemyScale18A280(o->scale70[0], sl, o);
    r3c_SetMode189DA0(o, sl, 0);
}
