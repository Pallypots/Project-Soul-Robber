/* Area m1, file 759: boss reaction pick (0x00173710) and timed move (0x00173CE0). Names inferred. */
#include <stdint.h>

typedef struct M1Bo759 {
    uint8_t _0[8]; int32_t kind; uint32_t drawFlags; uint32_t flags; uint8_t _14[0x30 - 0x14];
    uint8_t *res30; uint8_t _34[0x54 - 0x34]; float f54; uint8_t _58[8]; float pos[4];
} M1Bo759;
typedef struct M1Bs759 {
    uint8_t _0[0x50]; int32_t move; float f54; float t58; uint32_t f5c; int32_t clip;
    uint8_t _64[0x74 - 0x64]; float at[4]; uint8_t tm84[0xB8 - 0x84]; int32_t busy;
} M1Bs759;
typedef struct M1Clip759 { uint8_t _0[0x10]; float len; } M1Clip759;

extern uint8_t *g_playerObj;
extern float    m1_frameTime42C858;
double     sub_00113290d(M1Bo759 *o, const float *p);   /* 0x113290; value used on x87 */
double     sub_001B2770d(const float *a, const float *b);
void       m1_PlayClip172C90(M1Bs759 *s, int k);         /* regargs: s=EAX k=EDI */
M1Clip759 *sub_00083120(void *res, int clip);
void       sub_001AEDD0(void *h, float t);

/* 0x00173710: pick the reaction move for hit kind o->kind: kinds 0x10..0x14 just set
   move 1; kind 10 plays clip 8 or 7 by side; kind 0x17 picks by the current clip (move
   2, 5, 8 or 6, playing clip 0xF, 8 or 3, and for moves 5 and up also sets the clip
   length); kind 7 sets move 2 at clip 0xE else 1; kind 9 with flag 0x1000 plays clip
   0xA; others clip 3. Always resets the turn speed to 3 degrees a frame unit. */
void m1_BossReact173710(M1Bo759 *o, M1Bs759 *s)
{
    int k;
    M1Clip759 *c;
    volatile int kv;
    volatile float two = 2.0f;            /* keeps len * 2 a multiply */

    o->flags |= 4;
    kv = o->kind;                         /* volatile keeps both range tests */
    if (kv >= 0x10 && kv <= 0x14) {
        s->move = 1;
        return;
    }
    s->busy = 1;
    k = -1;
    if (o->kind == 10) {
        if (sub_00113290d(o, (float *)(g_playerObj + 0x60)) > 0.0f)
            k = 8;
        else
            k = 7;
        goto play;
    }
    if (o->kind == 0x17) {
        switch (s->clip) {
        case 14:
            k = 0xF;
        case 15:
            s->move = 2;
            break;
        case 6:
        case 7:
            k = 8;
        case 8:
            s->move = 5;
            break;
        case 1:
        case 3:
            k = 3;
            if (sub_001B2770d(o->pos, s->at) == 0.0f) {
                s->move = 8;
            } else {
                o->f54 -= 0.1f;
                s->move = 6;
            }
            break;
        default:
            s->move = 1;
            break;
        }
        s->busy = 0;
        if (k < 0)
            goto done;
    play:
        m1_PlayClip172C90(s, k);
        if (o->kind == 0x17 && s->move >= 5) {
            c = sub_00083120(o->res30, s->clip);
            sub_001AEDD0(*(void **)(o->res30 + 0x14), c->len * two);
        }
        goto done;
    }
    if (o->kind == 7) {
        s->busy = 0;
        s->move = (s->clip == 0xE) + 1;
        goto done;
    }
    if (o->kind == 9 && (s->f5c & 0x1000))
        k = 0xA;
    else
        k = 3;
    goto play;
done:
    s->f54 = m1_frameTime42C858 * 0.0523598790f;
}

typedef struct M1Mdl759 { uint8_t _0[0xC4]; float speed; } M1Mdl759;
void   sub_000ED780b(M1Bo759 *o);                        /* leave the move */
int    sub_00172EE0(uint8_t *tm, float step);            /* regarg tm=EAX: timer advance, 1 when due */
int    sub_00172FF0(uint8_t *tm);                        /* regarg tm=EAX: timer done */
void   m1_AnimScale0EE6D0(M1Bo759 *o, float s);
int    sub_000833E0(uint8_t *anim);

/* 0x00173CE0: timed boss move. With no time left, leave. Phases 0-2 run the timer at
   0.2 x time (stepping the clip timer by frame x 0.0122 x 2), phase 3+ at time x 2 x
   rate. Phase 0 waits for the clip end, then plays clip 3 (+7 for kind 9 with flag
   0x1000) at double speed, or jumps two phases when the timer fired; phase 1 plays
   clip 2 (+7) when it fired; both clear draw flag 0x20 and set flag 0x100. Phase 2
   stores the rate and caps the time at 0.5 once the timer ends. */
void m1_TimedMove173CE0(M1Bo759 *o, M1Bs759 *s)
{
    volatile float two = 2.0f;            /* keeps x*2 a multiply with the 2.0 constant */
    float v;
    int k = 0;
    volatile int zero = 0;                /* stops cl folding 7 + 3 on the k == 0 path */

    if (0.0f >= s->t58) {
        sub_000ED780b(o);
        return;
    }
    if (s->move < 3) {
        v = s->t58 * 0.2f;
        k = sub_00172EE0(s->tm84, m1_frameTime42C858 * 0.0122173047f * two);
    } else {
        v = s->t58 * two * s->f54;
    }
    m1_AnimScale0EE6D0(o, v);
    switch (s->move) {
    case 0:
        if (!sub_000833E0(o->res30))
            break;
        if (!k) {
            m1_PlayClip172C90(s, ((o->kind == 9 && (s->f5c & 0x1000)) ? 7 : zero) + 3);
            ((M1Mdl759 *)*(uint8_t **)(o->res30 + 0x14))->speed *= two;
            s->move++;
            break;
        }
        m1_PlayClip172C90(s, ((o->kind == 9 && (s->f5c & 0x1000)) ? 7 : 0) + 2);
        o->drawFlags &= ~0x20u;
        o->flags |= 0x100;
        s->move += 2;
        break;
    case 1:
        if (!k)
            break;
        m1_PlayClip172C90(s, ((o->kind == 9 && (s->f5c & 0x1000)) ? 7 : 0) + 2);
        o->drawFlags &= ~0x20u;
        o->flags |= 0x100;
        s->move++;
        break;
    case 2:
        if (sub_00172FF0(s->tm84) && s->t58 > 0.5f) {
            s->f54 = v;
            s->t58 = 0.5f;
            s->move++;
        }
        break;
    }
}
