/* Area m1: waiting enemy AI block and the message it reacts to (0x001784E0). Names inferred. */
#ifndef M1_AIWAIT_H
#define M1_AIWAIT_H
#include <stdint.h>

typedef struct M1AiWaitObj {
    uint8_t  unk00[0x0C];
    uint32_t flags0C;                 /* +0x0C */
} M1AiWaitObj;

typedef struct M1AiWait {
    uint8_t  unk000[0x50];
    int32_t  state50;                 /* +0x050 */
    uint8_t  unk054[0x74 - 0x54];
    float    wait74;                  /* +0x074 */
    float    at78[4];                 /* +0x078 (at78[1] doubles as a timer) */
    uint8_t  unk088[0x278 - 0x88];
    uint32_t alert278;                /* +0x278 bit 0: alerted */
} M1AiWait;

typedef struct M1AiWaitMsg {
    int32_t  kind00;                  /* +0x00 */
    uint8_t  unk04[0x20 - 0x04];
    float    pos20[4];                /* +0x20 */
} M1AiWaitMsg;

#endif
