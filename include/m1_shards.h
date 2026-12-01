/* Area m1: breakable object whose four pieces fly apart (0x000C77B0). Names inferred. */
#ifndef M1_SHARDS_H
#define M1_SHARDS_H
#include <stdint.h>

typedef struct M1ShardBone {          /* 0x108 bytes */
    uint8_t  unk000[0x30];
    float    pos30[4];                /* +0x30 */
    uint8_t  unk040[0x108 - 0x40];
} M1ShardBone;

typedef struct M1ShardSkel {
    uint8_t  unk000[0xC4];
    M1ShardBone *bonesC4;             /* +0xC4 */
} M1ShardSkel;

typedef struct M1ShardModel {
    uint8_t  unk00[0x20];
    M1ShardSkel *skel20;              /* +0x20 */
} M1ShardModel;

typedef struct M1Shard {              /* 0x24 bytes */
    float    vel00[4];                /* +0x00 */
    float    spin10[4];               /* +0x10 */
    float    time20;                  /* +0x20 */
} M1Shard;

typedef struct M1ShardObj {
    uint8_t  unk000[0x58];
    M1Shard  shards58[4];             /* +0x058 */
    M1ShardModel *modelE8;            /* +0x0E8 */
} M1ShardObj;

#endif
