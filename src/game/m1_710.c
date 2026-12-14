/* Area m1, file 710: queue the frame register command (0x00038A10). Names inferred. */
#include <stdint.h>

typedef struct M1Cmd710 { int64_t packed00; int32_t on08; int32_t f0C; } M1Cmd710;
typedef struct M1Frame710 { uint8_t unk00[0x18]; uint32_t a, b, c; } M1Frame710;   /* +0x18 */
extern int32_t m1_cmdCount3DA390;
extern M1Cmd710 m1_cmds3DA398[16];
M1Frame710 *sub_001BB230(void);
uint32_t    sub_001BB240(uint32_t c, uint32_t a, uint32_t b);

/* 0x38A10: queue GS register 0x4E (frame) built from the current frame
   buffer: its base word, the width word c above bit 24 and, when show is 0,
   bit 32 set. Spins once 16 commands are queued. */
void m1_CmdPushFrame038A10(int show)
{
    M1Frame710 *fr = sub_001BB230();
    uint32_t v = sub_001BB240(fr->c, fr->a, fr->b);
    int volatile off = (show == 0);   /* keeps the 64-bit shift (cl folds a known 0/1) */
    int64_t q = ((((int64_t)off << 8) | fr->c) << 24) | v;

    if (m1_cmdCount3DA390 >= 16)
        for (;;) ;
    m1_cmds3DA398[m1_cmdCount3DA390].packed00 = q;
    m1_cmds3DA398[m1_cmdCount3DA390].on08 = 0x4E;
    m1_cmds3DA398[m1_cmdCount3DA390].f0C = 0;
    m1_cmdCount3DA390++;
}
