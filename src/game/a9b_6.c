/* Area a9b, file 6: reset the four 0x88-byte records at 0x00400A88 (0x00193990). Names inferred. */
#include "a9b.h"

#define F32(p, o) (*(float *)((p) + (o)))
#define I32(p, o) (*(int32_t *)((p) + (o)))
#define U16(p, o) (*(uint16_t *)((p) + (o)))

/* 0x00193990: reset every record: owner and +4 cleared, +8 = -1, its
   vectors zeroed, two weights (+0x48, +0x58) set to 1 and +0x68 to 1.7.
   The original walks the records with a pointer biased to +0x44; a
   volatile walk pointer keeps that bias, so the fields are written at
   fixed offsets from it (offsets below are from the walk pointer). */
void a9b_RecReset193990(void)
{
    uint8_t *volatile w;
    uint8_t *p;
    for (w = (uint8_t *)&a9b_g400A88[0] + 0x44; (intptr_t)w < (intptr_t)((uint8_t *)&a9b_g400A88[4] + 0x44);
         w += sizeof(a9b_Rec88)) {
        p = w;
        I32(p, -0x44) = 0;              /* obj */
        I32(p, -0x40) = 0;
        I32(p, -0x3C) = -1;
        F32(p, -0x38) = 0.0f;
        U16(p, -0x34) = 0;
        F32(p, -0x18) = 0.0f;
        F32(p, -0x14) = 0.0f;
        F32(p, -0x10) = 0.0f;
        F32(p, -0x0C) = 0.0f;
        F32(p, -0x28) = 0.0f;
        F32(p, -0x24) = 0.0f;
        F32(p, -0x20) = 0.0f;
        F32(p, -0x1C) = 0.0f;
        F32(p, -0x08) = 0.0f;
        F32(p, -0x04) = 0.0f;
        F32(p, 0x00) = 0.0f;
        F32(p, 0x04) = 1.0f;
        F32(p, 0x14) = 1.0f;
        F32(p, 0x08) = 0.0f;
        F32(p, 0x0C) = 0.0f;
        F32(p, 0x20) = 0.0f;
        F32(p, 0x24) = 1.7f;
        U16(p, 0x28) = 0;
    }
}
