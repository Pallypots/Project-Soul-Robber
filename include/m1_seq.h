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
    uint8_t unk004[0x120 - 4];
    int32_t id120;             /* +0x120 */
    uint8_t unk124[0x260 - 0x124];
} M1Actor260;
extern M1Actor260 m1_actors4242C0[32];  /* 0x004242C0 */

int  sub_000D9A70(int ev);                 /* event happened */
void sub_000A42F0(int slot, int v);
void sub_000A2CA0(int slot, int bits);
void sub_000A2CC0(int slot, int bits);
void aab_Hide1B3F0(int id);
void a80_SetFlag10000(void);
#endif
