/* Area m1: pooled effect object records (0x150 bytes) spawned by 0x00174FB0. Names inferred. */
#ifndef M1_FXOBJ_H
#define M1_FXOBJ_H
#include <stdint.h>

typedef struct M1FxNode {
    uint8_t  unk00[0x3C];
    struct M1FxNode *next3C;          /* +0x3C */
} M1FxNode;

typedef struct M1FxObj {              /* 0x150 bytes */
    uint8_t  unk000[8];
    int32_t  kind08;                  /* +0x008 template id */
    uint32_t flags0C;                 /* +0x00C bit 0: in use */
    int32_t  state10;                 /* +0x010 */
    uint8_t  unk014[0x3C - 0x14];
    M1FxNode *child3C;                /* +0x03C first child node */
    uint8_t  unk040[0x50 - 0x40];
    float    rot50[4];                /* +0x050 */
    float    pos60[4];                /* +0x060 */
    uint8_t  unk070[0x80 - 0x70];
    float    vel80[4];                /* +0x080 */
    uint8_t  unk090[0x14C - 0x90];
    int32_t  layer14C;                /* +0x14C */
} M1FxObj;

typedef struct M1FxSlot {
    uint8_t  unk000[0x278];
    int32_t  link278;                 /* +0x278 */
} M1FxSlot;

typedef struct M1EnemySlot {
    uint8_t  unk000[0x278];
    uint8_t *ai278;                   /* +0x278 AI work block */
} M1EnemySlot;

typedef void (*M1EnemyFn)(void);
typedef struct M1EnemyHooks {
    uint8_t  unk00[0x24];
    M1EnemyFn tick24;                 /* +0x24 */
    M1EnemyFn step28;                 /* +0x28 */
    M1EnemyFn hit2C;                  /* +0x2C */
} M1EnemyHooks;

typedef int (*M1EnemyInit)(M1FxObj *e, M1EnemySlot *s, int arg);
typedef struct M1EnemyKind { M1EnemyInit init; int32_t a4; int32_t a8; } M1EnemyKind;   /* 12 bytes */

typedef int (*M1FxInit)(M1FxObj *e, M1FxSlot *s, int arg);
typedef struct M1FxKind { M1FxInit init; int32_t a4; int32_t a8; } M1FxKind;   /* 12 bytes */

#endif
