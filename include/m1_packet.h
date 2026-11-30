#ifndef M1_PACKET_H
#define M1_PACKET_H
/* GIF-style packet stream for area m1 (seen in 0x38B50, 0x38BF0). Names inferred.
   m1_260.c still carries a per-file copy (M1Pk260) to merge. */
#include <stdint.h>

typedef struct M1PackStream {
    uint8_t  unk00[4];
    uint8_t *cur;           /* +0x04  write position */
    int32_t  total;         /* +0x08 */
    int32_t  left;          /* +0x0C */
    uint8_t  unk10[4];
    int32_t  n;             /* +0x14  registers per loop */
    uint32_t nib18[0x58];   /* +0x18  4-bit register ids */
    int32_t  chunk;         /* +0x178 */
    int32_t  repeat;        /* +0x17C  loops to repeat */
} M1PackStream;

typedef struct M1PackCmd { uint64_t tag; uint64_t regs; } M1PackCmd;

/* A queued A+D register list (seen in 0x38AD0). */
typedef struct M1GsRegList {
    uint8_t  unk00[0x10];
    uint32_t head;          /* +0x10  first data word */
    uint8_t  unk14[0x70 - 0x14];
    int32_t  count;         /* +0x70 */
    uint8_t  unk74[4];
    M1PackCmd ent[1];       /* +0x78  count entries */
} M1GsRegList;

/* 0x38B50 takes the stream in ECX; written as an ordinary parameter. */
M1PackCmd *m1_PackTag38B50(M1PackStream *s, void *out);

#endif
