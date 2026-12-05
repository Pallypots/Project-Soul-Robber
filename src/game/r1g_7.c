/* Area r1g, group 7: draw command list runner (0x00014BE0). Names inferred. */
#include "r1g.h"

/* One draw command; the first byte picks the handler. Handlers take the
   command (regarg ESI) and return the next one. */
typedef struct R1gCmd { uint8_t kind00; } R1gCmd;
typedef struct R1gCmdOpen {          /* kind 2 */
    uint8_t  kind00, pad01;
    uint16_t a02;
    R1gCmd  *next04;
    int32_t  b08, c0C;
} R1gCmdOpen;
typedef struct R1gCmdSend {          /* kind 3 */
    uint8_t  kind00, b01;
    uint16_t pad02;
    uint16_t w04, w06;
    R1gCmd  *next08;
    int32_t  a0C, a10, a14, a18, a1C, a20;
} R1gCmdSend;

extern R1gCmd *r1b_g432680[2];       /* 0x00432680 double-buffered list heads */
extern int32_t r1b_g432688;          /* 0x00432688 current buffer */
R1gCmd *sub_00013CA0(R1gCmd *c);     /* textured sprite */
R1gCmd *sub_00013E30(R1gCmd *c);     /* textured quad */
R1gCmd *sub_000140A0(R1gCmd *c);     /* textured box */
R1gCmd *sub_00014280(R1gCmd *c);     /* textured rect */
R1gCmd *sub_00014380(R1gCmd *c);     /* triangle */
R1gCmd *sub_000144F0(R1gCmd *c);     /* diamond */
R1gCmd *sub_000146D0(R1gCmd *c);     /* gradient strip (stack arg) */
R1gCmd *sub_000141B0(R1gCmd *c);     /* rect send */
void    sub_00013C00(int32_t a, int32_t b, int32_t c);
void    sub_00013B70(int a, int b, int c, int d, int e, int f, int g, int h, int i);
void    sub_00013B20(void);

/* 0x00014BE0: run every command queued in buffer (current + which), submit,
   clear that buffer and flip the current one. */
void r1g_RunCmds(int32_t which)
{
    R1gCmd *c = r1b_g432680[(r1b_g432688 + which) & 1];
    while (c) {
        switch (c->kind00) {
        case 0: c = sub_00013CA0(c); break;
        case 9: c = sub_00013E30(c); break;
        case 1: c = sub_000140A0(c); break;
        case 2: {
            R1gCmdOpen *o = (R1gCmdOpen *)c;
            sub_00013C00(o->a02, o->b08, o->c0C);
            c = o->next04;
            break;
        }
        case 3: {
            R1gCmdSend *s = (R1gCmdSend *)c;
            sub_00013B70(s->w04, s->b01, s->w06, s->a10, s->a0C, s->a14, s->a18, s->a1C, s->a20);
            c = s->next08;
            break;
        }
        case 4: c = sub_00014280(c); break;
        case 5: c = sub_00014380(c); break;
        case 6: c = sub_000144F0(c); break;
        case 7: c = sub_000146D0(c); break;
        case 8: c = sub_000141B0(c); break;
        }
    }
    sub_00013B20();
    r1b_g432680[(r1b_g432688 + which) & 1] = 0;
    r1b_g432688 ^= 1;
}
