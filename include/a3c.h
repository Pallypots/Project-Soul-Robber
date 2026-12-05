#ifndef A3C_H
#define A3C_H
#include "oogie.h"
#include "shared_decls.h"

/* 10-byte element of the paged table at 0x003DA314 (0x00037FF0). */
typedef struct A3cElem10 { uint8_t b[10]; } A3cElem10;
typedef struct A3cPaged {
    A3cElem10  *direct;     /* +0x00 first `count` elements */
    A3cElem10 **pages;      /* +0x04 256-element pages after that */
    uint16_t    count;      /* +0x08 */
} A3cPaged;

typedef struct A3cFlags24 { uint8_t unk00[0x24]; uint32_t flags; } A3cFlags24;
typedef struct A3cQuad { int32_t f00, f04, f08, f0C; } A3cQuad;
typedef struct A3cPktSrc {      /* packet source: a tag word then count quadwords */
    struct A3cQuad *cur00;      /* +0x00 write cursor */
    struct A3cQuad *end04;      /* +0x04 end after the last tag */
    int32_t i08;                /* +0x08 */
    int32_t i0C;                /* +0x0C */
    int32_t tag10;              /* +0x10 (low 3 bits = primitive kind) */
    uint8_t unk14[0x70 - 0x14];
    int32_t count70;            /* +0x70 */
    uint8_t unk74[0x78 - 0x74];
    A3cQuad q78[16];            /* +0x78, count70 entries */
    int32_t chunk178;           /* +0x178 loop chunk */
    int32_t i17C;               /* +0x17C */
} A3cPktSrc;
typedef struct A3cTriple { int32_t f00, f04, f08; } A3cTriple;
typedef struct A3cKey14 { uint8_t unk00[0x14]; int32_t key; } A3cKey14;
typedef struct A3cLink0C { uint8_t unk00[0x0C]; struct A3cLink0C *next; } A3cLink0C;
typedef struct A3cId0C { uint8_t unk00[0x0C]; int32_t id; } A3cId0C;
typedef struct A3cRec10 { uint8_t unk00[0x10]; int32_t f10; } A3cRec10;
typedef struct A3cHolder { int32_t f00; void *first; void *second; } A3cHolder;
/* Offset table: count, then count offsets relative to the table start (0x0003FA70). */
typedef struct A3cOffTab { uint32_t count; int32_t off[1]; } A3cOffTab;

typedef struct A3cRec2C { uint8_t b[0x2C]; } A3cRec2C;
typedef struct A3cRec1450 { uint8_t b[0x1450]; } A3cRec1450;

extern int32_t   a3c_tbl3DA2D8[5];  /* 0x003DA2D8 */
extern int32_t   a3c_g2C4460;       /* 0x002C4460 */
extern int32_t   a3c_g2C4464;       /* 0x002C4464 */
extern int32_t   a3c_busy3DA310;    /* 0x003DA310 */
extern A3cPaged *a3c_paged3DA314;   /* 0x003DA314 */
extern char      a3c_obj2C4090[];   /* 0x002C4090 */
extern int32_t   a3c_g3DA2FC;       /* 0x003DA2FC */
extern uint32_t  a3c_mask3DA330;    /* 0x003DA330 */
extern A3cPktSrc a3c_pkt3DA320;     /* 0x003DA320 (its tag10 is a3c_mask3DA330) */
extern int32_t   a3c_n3DA334;       /* 0x003DA334 */
extern int32_t   a3c_tbl3DA338[16]; /* 0x003DA338 */
extern int32_t   a3c_g3DA390;       /* 0x003DA390 */
/* Render view object at 0x003DCDA8 (0xB0 bytes; the screen width/height words follow at
   0x003DCE58/0x003DCE5C). Names inferred; the viewport word meanings are a Hypothesis. */
typedef struct A3cView {
    float    pos[4];          /* +0x00 */
    uint8_t  sub10[0x28];     /* +0x10  sub-object reset by 0x12010 */
    uint32_t mode;            /* +0x38 */
    uint32_t f3C;             /* +0x3C */
    uint8_t  unk40[0x94 - 0x40];
    uint16_t vp[8];           /* +0x94  viewport/scissor words in 1/16 pixel units */
    uint8_t  unkA4[0xB0 - 0xA4];
} A3cView;
extern A3cView   a3c_obj3DCDA8;     /* 0x003DCDA8 */
extern int32_t   a3c_w3DCE58, a3c_h3DCE5C, a3c_w3DA4A0, a3c_h3DCDA4;
extern A3cRec1450 a3c_tbl3DB944[];  /* 0x003DB944 */
extern int32_t   a3c_g3DCD94;       /* 0x003DCD94 */
extern A3cRec2C  a3c_tbl3DA4A8[];   /* 0x003DA4A8 */
extern int32_t   a3c_g3DDCB8;       /* 0x003DDCB8 */
extern int32_t   a3c_tbl2C4AD0[];   /* 0x002C4AD0 */
extern int32_t   a3c_g2C4AE8;       /* 0x002C4AE8 */
extern int32_t   a3c_tbl3DDCC0[];   /* 0x003DDCC0 */
extern int32_t   a3c_g3DDCE8;       /* 0x003DDCE8 */
extern uint32_t  a3c_flags3DE4F8;   /* 0x003DE4F8 */
extern int32_t   a3c_g3DE4F0, a3c_g3DE4F4;

void sub_00037AE0(void);
void sub_000580D0(void);
void sub_001A4FB0(void *p);
void sub_0003C3C0(void);
void sub_0003D8C0(void *node);
void sub_0003D990(void *p, int a, int b, int c);
void sub_001A7490(void);
void sub_001B9720(void);
void a3c_Clear16(A3cQuad *q);

/* Pool node: busy word at +0, next at +0x10 (0x000338A0 and neighbours). */
typedef struct A3cPNode {
    int32_t busy;           /* +0x00 */
    uint8_t unk04[0x0C];
    struct A3cPNode *next;  /* +0x10 */
    uint8_t unk14[4];
    int32_t f18;            /* +0x18 */
    uint8_t unk1C[4];
    uint8_t sub20[0x10];    /* +0x20 */
    uint8_t sub30[0x10];    /* +0x30 */
} A3cPNode;
typedef struct A3cChain3C { uint8_t unk00[0x3C]; struct A3cChain3C *next; } A3cChain3C;
typedef struct A3cPair { int32_t a, b; } A3cPair;
typedef struct A3cPoolHdr { int32_t count; void *head; } A3cPoolHdr;
typedef struct A3cPoolEnt { int32_t f00; A3cPoolHdr *owner; } A3cPoolEnt;
typedef struct A3cTask {
    uint8_t unk00[4];
    void   *fn;             /* +0x04 */
    uint8_t unk08[8];
    void   *arg;            /* +0x10 */
    int32_t f14;            /* +0x14 */
    uint8_t sub18[4];       /* +0x18 */
} A3cTask;
typedef struct A3cRec30 { uint8_t b[0x20]; uint8_t sub20[0x10]; } A3cRec30;

extern char     *a3b_base283698;     /* 0x00283698 */
extern A3cRec30 *a3c_ptr3DDCE0[];    /* 0x003DDCE0 */
/* light list at 0x003DDCC8 (count, head, tail); a non-null head means lights exist */
typedef struct A3cLightList { int32_t count; void *head; void *tail; } A3cLightList;
extern A3cLightList a3c_lights3DDCC8;  /* 0x003DDCC8 */
/* model with lit anchor points (kind 1 uses the one at +0x280, kind 9 the one at +0x370) */
typedef struct A3cModel { uint8_t u000[0x280]; float anchor280[4]; uint8_t u290[0x370 - 0x290]; float anchor370[4]; } A3cModel;
typedef struct A3cLitObj { uint8_t u00[0x8C]; int32_t kind8C; uint8_t u90[0xC4 - 0x90]; A3cModel *modelC4; } A3cLitObj;
typedef struct A3cLitPart { uint8_t u00[0x10]; void *node10; int32_t light14; float mtx18[16]; } A3cLitPart;
void m1_DirFromAngles03D2A0(A3cRec30 *p, float *out);  /* regarg p=EAX */
void m1_NearLights3D360(A3cLightList *l, int bit, float *dir1, float *dir2, float *col1, float *col2, const float *pos); /* regargs l=EAX bit=ECX */
void r4_MatBuildW1(void *m, const float *r0, const float *r1, const float *r2);
void rtc_MatrixOp40(void *m, void *a, void *b, void *c, void *d);
void r1b_RecSetPartValue(void *node, void *m);

void a3c_VecCopy(void *dst, const void *src);   /* 0x000F5D40 */
void sub_001B60C0(void *p);
void sub_001B6130(void *p);
void sub_00033B10(void);
int sub_00033B70(void *, void *);
void sub_00036290(void);
void *sub_000362F0(void *, void *);
void sub_000337A0(A3cPNode *n, void *a, void *b, void *c);
void sub_00033800(A3cPNode *n, void *a, void *b, void *c);
void sub_000338D0(A3cPNode *n, int a, int b);
void sub_001B6A60(void *p, float a);
void sub_0005A510(void *a, void *fn);
void sub_001B2150(void *p);
void *sub_001B26C0(void *p);
void sub_0003D540(void);
#endif
