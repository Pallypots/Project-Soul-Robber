/* Area m1: generic mob body as seen by the spawn set-up routines. Names inferred. */
#ifndef M1_MOB_H
#define M1_MOB_H
#include <stdint.h>

typedef struct M1Mob {
    uint8_t unk00[4];
    int32_t kind4;            /* +0x04 */
    int32_t subKind8;         /* +0x08 */
    uint32_t drawFlagsC;      /* +0x0C */
    uint32_t bodyFlags10;     /* +0x10 */
    uint8_t unk14[0x60 - 0x14];
    float pos60[4];           /* +0x60 */
    float scale70[4];         /* +0x70 x, y, z, w */
    uint8_t unk80[0x124 - 0x80];
    int32_t f124;             /* +0x124 */
    uint8_t unk128[0x170 - 0x128];
    struct M1MobModel *model170;  /* +0x170 */
} M1Mob;

typedef struct M1MobModel { uint8_t unk00[0xD0]; float colour[4]; } M1MobModel;   /* +0xD0 RGBA, 128 = normal */

/* link 0xD from 0x1D960: event offsets and attach callbacks */
typedef struct M1MobEvt {
    uint8_t unk00[0x14];
    int32_t f14;              /* +0x14 */
    float off18, off1C;       /* +0x18 */
    uint8_t unk20[4];
    void *onDetach24;         /* +0x24 */
    void *onAttach28;         /* +0x28 */
} M1MobEvt;

/* link 5 from 0x1D960: state block with animation tables */
typedef struct M1MobState {
    uint8_t unk00[0x54];
    float speed54, speed58;   /* +0x54 */
    uint8_t unk5C[0x74 - 0x5C];
    const void *anim74, *anim78;  /* +0x74 */
    uint8_t unk7C[0x80 - 0x7C];
    int32_t mode80;           /* +0x80 2 = stunned */
    uint8_t unk84[4];
    float stun88;             /* +0x88 stun time left */
    float time8C;             /* +0x8C time in the boss loop */
    uint8_t unk90[0xB0 - 0x90];
    int32_t hitB0;            /* +0xB0 cleared each frame */
    uint8_t unkB4[0xC0 - 0xB4];
    float shakeC0[4];         /* +0xC0 shake offset */
    float shakeD0, shakeD4;   /* +0xD0 shake amplitudes, decaying */
    float moveD8[4];          /* +0xD8 velocity added to the position */
    uint8_t unkE8[0x108 - 0xE8];
    float rumble108;          /* +0x108 time since the last push rumble */
} M1MobState;

void *sub_0001D960(M1Mob *o, int link);
void sub_000F5D60(M1Mob *o, float a, float b, float c, const float *v);
void sub_000F5DD0(M1Mob *o, float a, float b, const float *v);
void r2d_MoverSet(M1Mob *o, float a, const float *v, const float *w);
void sub_000F3B70(M1Mob *o, int n);
float sub_00171D50(int kind, int subKind, int k);
void sub_000F3D10(M1Mob *o, M1MobState *s, int st);
int  sub_000F3B50(M1Mob *o);                 /* boss phase (+0x50) */
void sub_000F3B00(M1Mob *o, uint32_t flags);
void sub_000F3CD0(M1Mob *o, M1MobState *s);  /* run the current state */
void sub_000F3C40(M1Mob *o);

#endif
