/* Area r1g, group 11: type-9 model build for a character unit (0x0001F4A0). Names inferred. */
#include "r1g.h"

/* 0x1E4C0 takes the description in edx; written as an ordinary parameter. */
int      r1_PickBlock(const R1gPartDesc *d);
uint8_t *a5b_CurHeapOp47560(const char *file, int line);           /* 0x00053B70 */
uint8_t *r4_StoreRet(void *src, uint8_t *buf, void *data, int k);  /* 0x001B1430, returns the end */
void     a5b_HeapShrink(void *p, int size);                         /* 0x00053890 */
void     r4b_Node5SetSource(R1gModel *m, int block, int a, int b, int c, void *src);   /* 0x001BB8B0 */
extern const char r1g_strPreset25FC54[];                            /* "## preset packet: ..." */
uint8_t *sub_001B2DA0(void *src, uint8_t *buf, void *data, int k);  /* 0x001B2DA0 type-1 store, returns the end */
extern int32_t m2_g37C4BC;

/* 0x0001F4A0: build a type-9 model for unit u from description d: a 16-byte source and the
   0xF0-byte model, the preset packet copied into a temporary buffer and shrunk to fit, the
   model initialised from them and placed at u's position. Unless d says no parts, set its
   texture and the two value pairs, allocate 0x180 bytes per used node for the parts and
   attach it to d's bone (if any). */
void r1g_CharUnitBuild9(R1gCharUnit *u, const R1gPartDesc *d)
{
    int block = r1_PickBlock(d);
    void *src = a5b_AllocCur(0x10, 0, 0xF4C);
    R1gModel *m = (R1gModel *)a5b_AllocCur(sizeof(R1gModel), 0, 0xF4E);
    uint8_t *buf = a5b_CurHeapOp47560(r1g_strPreset25FC54, 0xF56);
    void *nodes;
    a5b_HeapShrink(buf, r4_StoreRet(src, buf, d->data, m2_g37C4BC) - buf);
    r4b_NodeInitType9(m);
    r4b_Node5SetSource(m, block, 0, 0, 0, src);
    sub_000F5D40(m->at.t9.pos, u->pos90);
    u->model = m;
    if (d->noParts)
        return;
    r4_ModelSetCC(m, u->tex[0]);
    r4b_Node5SetE0(m, d->e0[0], d->e0[1]);
    r4_ModelSetE8(m, d->e8[0], d->e8[1]);
    nodes = a5b_AllocCur(m->used * 0x180, 0, 0xF6E);
    r4b_NodeAttachParts(nodes, m);
    u->nodeBuf = nodes;
    if (d->bone)
        r4_NodeAttach(d->bone, m);
}

/* 0x0001F5B0: the type-1 twin of 0x1F4A0: a 0x30-byte source, the packet copied with
   0x1B2DA0, the model initialised as type 1 and placed at u's position (+0xCC). Unless d says
   no parts, allocate 0x108 bytes per used node for the mesh items, set the bone offset from
   u's texture and the two value pairs, and attach it to d's bone (if any). */
void r1g_CharUnitBuild1(R1gCharUnit *u, const R1gPartDesc *d)
{
    int block = r1_PickBlock(d);
    void *src = a5b_AllocCur(0x30, 0, 0xF87);
    R1gModel *m = (R1gModel *)a5b_AllocCur(sizeof(R1gModel), 0, 0xF89);
    uint8_t *buf = a5b_CurHeapOp47560(r1g_srcCharUnit25FC08, 0xF8E);
    void *items;
    a5b_HeapShrink(buf, sub_001B2DA0(src, buf, d->data, m2_g37C4BC) - buf);
    r4e_Node1Init(m);
    r4b_Node5SetSource(m, block, 0, 0, 0, src);
    sub_000F5D40(m->at.pos1, u->pos90);
    u->model = m;
    if (d->noParts)
        return;
    items = a5b_AllocCur(m->used * 0x108, 0, 0xFA0);
    r4b_MeshAttachItems(items, m);
    u->nodeBuf = items;
    r4d_PartsBoneOffset(m, u->tex[0]);
    r4f_EmitASetPair(m, d->e0[0], d->e0[1]);
    r4_ModelSetE8(m, d->e8[0], d->e8[1]);
    if (d->bone)
        r4_NodeAttach(d->bone, m);
}
