/* Area m1, file 521: three-node model chain setup. Names inferred. */
#include <stdint.h>

typedef struct M1Node521 {
    uint8_t  unk000[0x88];
    void    *parts88;                 /* +0x088 */
    uint8_t  unk08C[0x94 - 0x8C];
    float    f94;                     /* +0x094 */
    uint8_t  unk098[0xC0 - 0x98];
    int32_t  recIdxC0;                /* +0x0C0 */
    struct M1Rec521 *recsC4;          /* +0x0C4 */
    uint8_t  unk0C8[0xCC - 0xC8];
    float    fCC, fD0, fD4, fD8;      /* +0x0CC */
    uint8_t  unk0DC[0xF0 - 0xDC];
    uint8_t  itemsF0[0x10];           /* +0x0F0 */
} M1Node521;

typedef struct M1Rec521 {                 /* 0x108 bytes */
    uint8_t  unk00[4];
    void   *(*fn04)(void *p);         /* +0x04 */
    void   *(*fn08)(void *p);         /* +0x08 */
    uint8_t  unk0C[4];
    int32_t  id10;                    /* +0x10 (or a node from here) */
    float    f14;                     /* +0x14 */
    float    f18, f1C, f20, f24, f28; /* +0x18 */
    uint8_t  node2C[0x108 - 0x2C];    /* +0x2C embedded node */
} M1Rec521;

extern uint8_t r1_blk42C860[], r4f_blk42CA00[];
extern float r1b_f37C4A0;
extern char m1_cirShdw25FC94[];
int   sub_00084C50(const char *name);
void *sub_00053AB0(int size, int a, int line);
int   sub_000AD090(void);
void  sub_001B2FE0(M1Node521 *n);
void  sub_001BB8B0(M1Node521 *n, void *src, int a, int b, int c, void *d);
void  sub_001B8E10(void *items, M1Node521 *n);
void  sub_001B30C0(M1Node521 *n, int bone);
void  sub_001B3210(M1Node521 *n, int a, int b);
void  sub_001B3160(M1Node521 *n);
void  sub_001B2150(M1Rec521 *r);
void  sub_001B2160(M1Node521 *n, M1Rec521 *r);
void  sub_001B1540(M1Node521 *n, int flags, int b);
void  sub_001B2020(M1Node521 *parent, M1Node521 *n);
void  sub_0001EC90(void *parts);
void *sub_0001ECD0(void *p);
void *sub_0001ED90(void *p);
void *sub_0001EDE0(void *p);
void *sub_0001EE30(void *p);

/* 0x0001FE70: set up node a and the two nodes chained under it (the first embedded in a's current record at +0x2C,
   the second in that node's record at +0x10): init, source block 0x42C860 / 0x42CA00 / 0x42C860 with d, attach
   items (a's items come from b, allocated at line 0x1643 when null), bone "cir_shdw", pairs 0x4A/0x4A/0x44, record
   packet hooks, model flags 0x51001/0x51001/0x5D001 and parts value 1000. */
void m1_ChainSetup1FE70(int id, void *d, M1Node521 *a, void *b, float k)
{
    int bone = sub_00084C50(m1_cirShdw25FC94);
    M1Rec521 *r;
    M1Node521 *n;
    if (!b)
        b = sub_00053AB0(0x644, 0, 0x1643);
    sub_000AD090();
    sub_001B2FE0(a);
    sub_000AD090();
    sub_001BB8B0(a, r1_blk42C860, 0, 0, 0, d);
    sub_000AD090();
    sub_001B8E10(b, a);
    sub_000AD090();
    sub_001B30C0(a, bone);
    sub_001B3210(a, 0x4A, 0);
    a->fD4 = 0.0f;
    a->fD0 = 0.0f;
    a->fCC = 0.0f;
    a->fD8 = 0.0f;
    sub_001B3160(a);
    r = &a->recsC4[a->recIdxC0];
    sub_001B2150(r);
    r->fn04 = sub_0001ECD0;
    r->fn08 = sub_0001ED90;
    r->f18 = 1.0f;
    r->f1C = 0.0f;
    r->f20 = 0.0f;
    r->f24 = 0.0f;
    r->f28 = 1.0f;
    r->id10 = id;
    r->f14 = k;
    sub_001B2160(a, r);
    n = (M1Node521 *)r->node2C;
    sub_001B1540(a, 0x51001, 0);
    a->f94 = 1000.0f;
    if (a->parts88) {
        r1b_f37C4A0 = 1000.0f;
        sub_0001EC90(a->parts88);
    }

    sub_000AD090();
    sub_001B2FE0(n);
    sub_000AD090();
    sub_001BB8B0(n, r4f_blk42CA00, 0, 0, 0, d);
    sub_000AD090();
    sub_001B8E10(n->itemsF0, n);
    sub_000AD090();
    sub_001B30C0(n, bone);
    sub_001B3210(n, 0x4A, 0);
    n->fD4 = 0.0f;
    n->fD0 = 0.0f;
    n->fCC = 0.0f;
    n->fD8 = 0.0f;
    sub_001B3160(n);
    r = &n->recsC4[n->recIdxC0];
    sub_001B1540(n, 0x51001, 0);
    sub_001B2020(a, n);
    n->f94 = 1000.0f;
    if (n->parts88) {
        r1b_f37C4A0 = 1000.0f;
        sub_0001EC90(n->parts88);
    }
    sub_001B2150(r);
    r->fn08 = sub_0001EDE0;
    sub_001B2160(n, r);

    n = (M1Node521 *)&r->id10;
    sub_000AD090();
    sub_001B2FE0(n);
    sub_000AD090();
    sub_001BB8B0(n, r1_blk42C860, 0, 0, 0, d);
    sub_000AD090();
    sub_001B8E10(n->itemsF0, n);
    sub_000AD090();
    sub_001B30C0(n, bone);
    sub_001B3210(n, 0x44, 0);
    r = &n->recsC4[n->recIdxC0];
    sub_001B1540(n, 0x5D001, 0);
    sub_001B2020(a, n);
    n->f94 = 1000.0f;
    if (n->parts88) {
        r1b_f37C4A0 = 1000.0f;
        sub_0001EC90(n->parts88);
    }
    sub_001B2150(r);
    r->fn08 = sub_0001EE30;
    sub_001B2160(n, r);
}
