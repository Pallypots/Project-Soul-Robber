#ifndef M1_FALLER_H
#define M1_FALLER_H
#include <stdint.h>
/* Falling, tumbling debris driven by 0x000F66E0: it drops and spins, bounces off the
   ground three times, then lies flat and fades out. */
typedef struct M1FallModel {
    uint8_t  unk00[0x50];
    float    rot50, rot54, rot58; /* +0x50 */
    uint8_t  unk5C[4];
    float    pos60[4];           /* +0x60 */
    uint8_t  unk70[0x9C - 0x70];
    float    alpha9C;            /* +0x9C */
} M1FallModel;
typedef struct M1Faller {
    uint8_t  unk000[0x98];
    M1FallModel *model98;        /* +0x098 */
    uint8_t  unk09C[0xF8 - 0x9C];
    int32_t  stateF8;            /* +0x0F8 1 falling, 2 fading, 3 done */
    float    fallFC;             /* +0x0FC vertical speed */
    float    prev100[4];         /* +0x100 position before the step */
    int16_t  bounce110;          /* +0x110 */
    uint8_t  unk112[2];
    float    scale114;           /* +0x114 */
} M1Faller;
typedef struct M1CollHit { uint8_t unk00[0x40]; float pos40[4]; } M1CollHit;
typedef struct M1CollCtx { uint8_t unk00[0x54]; void *world54; } M1CollCtx;
extern M1CollCtx *m1_coll42C8E4;            /* 0x0042C8E4 */
void  m1_FallerStep0F66E0(M1Faller *o);     /* 0x000F66E0 */
#endif
