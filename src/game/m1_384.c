/* Area m1, file 384: third enemy type reaction entry. Names inferred. */
#include "m1_enemy3.h"

int m1_AiGoto113040b(M1Actor *o, M1EnemyAi *e, int st);

/* 0x186470: start reaction state k: reset the controller, clear the knock-down flags, stop
   moving, copy the AI's facing flag into the state and go to k.
   Inputs o in EBX, e in EDI; written as ordinary parameters. */
void m1_React3_186470(M1Actor *o, M1EnemyAi *e, int k) {
    M1Enemy3State *s = (M1Enemy3State *)e->st;
    uint32_t f;
    m1_AiReset1134B0(e);
    o->drawFlags |= 0x20;
    o->bodyFlags &= 0xFFFFFFD8u;
    e->ctlFlags &= ~0x100u;
    f = s->flags & 0xFFFFE7EFu;
    s->flags = f;
    s->vel[0] = 0.0f;
    s->vel[1] = 0.0f;
    s->vel[2] = 0.0f;
    if (e->aiFlagByte[0] & 1) {
        s->flags = f | 2;
        m1_AiGoto113040(o, e, k);
    } else {
        s->flags = f & ~2u;
        m1_AiGoto113040b(o, e, k);   /* second name for the same function: our cl would merge the two calls */
    }
}

/* One step of a scripted reaction (0x18 bytes); a step with kind 0 ends the list. */
typedef struct M1ScriptStep {
    int32_t  kind;          /* +0x00 */
    int32_t  op;            /* +0x04  index into the 10 step handlers */
    uint8_t  unk08[0x18 - 0x08];
} M1ScriptStep;
typedef int (*M1ScriptOp)(M1Actor *o, M1EnemyAi *e, M1ScriptStep *step);
extern M1ScriptStep *m1_scripts32C288[];
extern M1ScriptOp    m1_scriptOps32C2C0[10];

/* 0x186160: run script n's steps until one fails (returns 0) or the list ends (returns 1).
   A missing script, a bad op index or an empty handler hangs.
   Inputs n in EAX, o in EBX, e in EDI; written as ordinary parameters. */
int m1_RunScript186160(int n, M1Actor *o, M1EnemyAi *e) {
    M1ScriptStep *step = m1_scripts32C288[n];
    M1ScriptOp op;
    if (!step)
        for (;;);
    if (step->kind) {
        do {
            if (step->op < 0)
                for (;;);
            if (step->op >= 10)
                for (;;);
            op = m1_scriptOps32C2C0[step->op];
            if (!op)
                for (;;);
            if (!op(o, e, step))
                return 0;
            step++;
        } while (step->kind);
    }
    return 1;
}
