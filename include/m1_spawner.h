/* Area m1: enemy spawner AI block (0x00134DB0). Names inferred. */
#ifndef M1_SPAWNER_H
#define M1_SPAWNER_H
#include <stdint.h>

typedef struct M1SpawnerRig {
    uint8_t  unk000[0x0C];
    uint32_t flags0C;                 /* +0x00C bit 0 wave mode, bits 20-22 tiers unlocked */
    uint8_t  unk010[0x18C - 0x10];
    int32_t  max18C;                  /* +0x18C most alive at once */
    int32_t  left190;                 /* +0x190 spawns left in the wave */
    int32_t  rounds194;               /* +0x194 */
} M1SpawnerRig;

typedef struct M1SpawnerHost {
    uint8_t  unk000[0x270];
    float    lifeMax270;              /* +0x270 */
    float    life274;                 /* +0x274 */
    M1SpawnerRig *rig278;             /* +0x278 */
} M1SpawnerHost;

#endif
