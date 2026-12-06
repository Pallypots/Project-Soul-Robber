/* Area m1, file 683: spawn an object of a kind from the pool (0x0F37B0). Names inferred. */
#include <stdint.h>

/* Per-file views: pool object and template, 0x150 bytes each. */
typedef struct M1Po683 {
    uint8_t  unk000[8];
    int32_t  kind08;        /* +0x08 template kind */
    uint32_t flags0C;       /* +0x0C bit 0 in use */
    int32_t  i10;           /* +0x10 */
    uint8_t  unk014[0x80 - 0x14];
    float    v80[4];        /* +0x80 */
    uint8_t  unk090[0x150 - 0x90];
} M1Po683;

extern M1Po683 *m1_pool3F6100;            /* 0x003F6100 object pool */
extern int32_t *m1_poolCount3F60FC;       /* 0x003F60FC */
extern M1Po683 *m1_tpls3F60F8;            /* 0x003F60F8 templates */
extern int32_t *m1_tplCount3F60F4;        /* 0x003F60F4 */
extern void    *a80_ctx42C8E4;            /* 0x0042C8E4 */
int  sub_000F3140(int kind);              /* slots a kind takes (2, 1 or 0) */
void m1_ChainCopy22380(M1Po683 *d, M1Po683 *tpl, void *ctx);
M1Po683 *sub_001089C0(M1Po683 *o);
M1Po683 *m1_ShardSpawn112020(M1Po683 *o, int a, int b, int c);
M1Po683 *sub_0010C6B0(M1Po683 *o, int a, int b, int c);
M1Po683 *r2c_MinionAttach(M1Po683 *o);
M1Po683 *r2c_CtlAttach(M1Po683 *o);
M1Po683 *r2c_BodyAttach(M1Po683 *o);
M1Po683 *sub_000F5BB0(M1Po683 *o);
M1Po683 *sub_000F2FE0(M1Po683 *o, int a, int b, int c);
M1Po683 *r2c_ScrAttach(M1Po683 *o);
M1Po683 *r2c_Obj90Attach(M1Po683 *o);
M1Po683 *r2c_HelperAttach(M1Po683 *o);
/* 0x00104C90; one name per case keeps kinds 12 and 13 apart */
M1Po683 *sub_00104C90(M1Po683 *o, int c);
M1Po683 *sub_00104C90b(M1Po683 *o, int c);

/* Inline copy of 0x000F3140. */
static int m1_Slots683(int kind)
{
    switch (kind) {
    case 0:
        return 2;
    case 0x01: case 0x02: case 0x03: case 0x04: case 0x05: case 0x06: case 0x07: case 0x08:
    case 0x09: case 0x0A: case 0x0B: case 0x0C: case 0x0D: case 0x0E: case 0x0F: case 0x10:
    case 0x11: case 0x12: case 0x13: case 0x14: case 0x15: case 0x16: case 0x17: case 0x18:
    case 0x19: case 0x1A: case 0x1B: case 0x1C: case 0x1D: case 0x1E: case 0x1F: case 0x20:
    case 0x21:
        return 1;
    }
    return 0;
}

/* 0x000F37B0: take a free run of pool slots for kind (0..0x22), copying
   the kind's template into each slot (kinds 12 and 13 have none), mark
   it in use, reset it and run the kind's setup with (a, b, c). Returns
   the object, or 0 when there is no template or no free slot. */
M1Po683 *m1_SpawnKind0F37B0(int kind, int a, int b, int c)
{
    M1Po683 *pool = m1_pool3F6100;
    M1Po683 *tpl, *o, *p;
    int n, i, k, cnt;

    if (pool == 0)
        for (;;)
            ;
    if (kind < 0 || kind > 0x22)
        return 0;
    n = sub_000F3140(kind);
    if (kind != 0xC && kind != 0xD) {
        cnt = *m1_tplCount3F60F4;
        tpl = m1_tpls3F60F8;
        for (i = 0; i < cnt; i++)
            if (tpl[i].kind08 == kind)
                break;
        if (i == cnt)
            return 0;
        tpl = &tpl[i];
        cnt = *m1_poolCount3F60FC;
        for (i = 0; i < cnt; i += n)
            if (!(pool[i].flags0C & 1))
                break;
        if (i == cnt)
            return 0;
        o = &pool[i];
        p = o;
        for (k = 0; k < m1_Slots683(kind); k++) {
            m1_ChainCopy22380(p, tpl, a80_ctx42C8E4);
            p++;
        }
    } else {
        cnt = *m1_poolCount3F60FC;
        for (i = 0; i < cnt; i += n)
            if (!(pool[i].flags0C & 1))
                break;
        if (i == cnt)
            return 0;
        o = &pool[i];
    }
    o->flags0C |= 1;
    o->i10 = 0;
    o->v80[0] = 0.0f;
    o->v80[1] = 0.0f;
    o->v80[2] = 0.0f;
    o->v80[3] = 1.0f;
    switch (kind) {
    case 0:
        return sub_001089C0(o);
    case 2:
        return sub_0010C6B0(o, a, b, c);
    case 3:
        return r2c_MinionAttach(o);
    case 4:
        return r2c_CtlAttach(o);
    case 5:
        return r2c_BodyAttach(o);
    case 6:
        return sub_000F5BB0(o);
    case 7:
        return sub_000F2FE0(o, a, b, c);
    case 10:
        return r2c_HelperAttach(o);
    case 8:
        return r2c_ScrAttach(o);
    case 9:
        return r2c_Obj90Attach(o);
    case 1: case 14: case 15:
        return m1_ShardSpawn112020(o, a, b, c);
    case 12:
        return sub_00104C90(o, c);
    case 13:
        return sub_00104C90b(o, c);
    }
    return o;
}
