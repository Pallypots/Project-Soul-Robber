#ifndef M1_SEQ_H
#define M1_SEQ_H
#include <stdint.h>
/* Scripted-sequence state used by the 0xAxxxx/0xBxxxx step handlers:
   cmd 0 clears, 1 arms (step 10), 3 stops; other commands tick. */
typedef struct M1Seq {
    uint32_t flags00;          /* +0x00 */
    int32_t  step04;           /* +0x04 */
    int32_t  ticks08;          /* +0x08 */
} M1Seq;

/* 32-entry 0x260 table at 0x004242C0 (actors driven by the scripts). */
typedef struct M1Actor260 {
    union { int32_t flags00; int8_t flagsB00; }; /* +0x000 bit 7 of byte 0 = active */
    int32_t kind04;            /* +0x004 */
    float   f08, f0C;          /* +0x008 */
    float   f10;               /* +0x010 scale/alpha */
    float   f14;               /* +0x014 */
    uint8_t unk018[0x20 - 0x18];
    int32_t state20;           /* +0x020 */
    uint8_t unk024[8];
    float   f2C;               /* +0x02C */
    uint8_t unk030[4];
    float   f34;               /* +0x034 floor height */
    uint8_t unk038[8];
    union { float v40[4]; int32_t state40; }; /* +0x040 (state40: step in 0x90B90) */
    uint8_t unk050[4];
    float   angle54;           /* +0x054 */
    uint8_t unk058[8];
    float   v60[4];            /* +0x060 */
    float   v70[4];            /* +0x070 position */
    float   v80[4];            /* +0x080 rotation */
    union { float spin90; float timer90; };   /* +0x090 spin rate; timer in 0xA6770 */
    union { float bounces94; float scale94; }; /* +0x094 bounces (0xA6040); bob/scale in 0xA6770 */
    union { float t98; float spin98; };        /* +0x098 timer; spin rate in 0xA6770 */
    union { float f9C; float hops9C; };        /* +0x09C scale; bounce count in 0xA6770 */
    float   vA0[4];            /* +0x0A0 */
    float   vB0[4];            /* +0x0B0 target point (x, -, z) in 0x90580 */
    uint8_t unk0C0[0xD0 - 0xC0];
    int32_t bitD0;             /* +0x0D0 story bit set when collected */
    uint8_t unk0D4[4];
    void   *modelD8;           /* +0x0D8 */
    uint8_t unk0DC[0x100 - 0xDC];
    float   f100;              /* +0x100 timer */
    float   f104;              /* +0x104 second timer */
    float   f108;              /* +0x108 third timer */
    uint8_t unk10C[0x110 - 0x10C];
    int32_t i110;              /* +0x110 path number */
    int32_t i114;              /* +0x114 path point index */
    uint8_t unk118[0x11C - 0x118];
    uint32_t flags11C;         /* +0x11C bit 0x1000 = keep the partner shown */
    union { int32_t id120; struct M1Pool150 *obj120; }; /* +0x120 handle, or the spawned pool object */
    uint8_t unk124[0x14C - 0x124];
    int32_t h14C;              /* +0x14C attached handle */
    int32_t h150;              /* +0x150 attach handle */
    int32_t h154;              /* +0x154 sound handle */
    uint8_t unk158[0x15C - 0x158];
    float   box15C[8][4];      /* +0x15C local box corners */
    float   box1DC[8][4];      /* +0x1DC world box corners */
    int32_t i25C;              /* +0x25C */
} M1Actor260;
extern M1Actor260 m1_actors4242C0[32];  /* 0x004242C0 */

int  sub_000D9A70(int ev);                 /* event happened */
void sub_000A42F0(int slot, int v);
void sub_000A2CA0(int slot, int bits);
void sub_000A2CC0(int slot, int bits);
void aab_Hide1B3F0(int id);
void a80_SetFlag10000(void);
#endif
