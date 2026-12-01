/* Area r2d, group 10: stage ending sequence step (0x000E4C00). Names inferred. */
#include "r2d.h"

typedef struct R2dEndNode { struct R2dEndNode *next0; uint8_t unk04[8]; int32_t comp0C; } R2dEndNode;
typedef struct R2dEndRec { uint8_t unk00[0x30]; R2dModel *m30; } R2dEndRec;

extern float   r2d_endFade317DF8;       /* 0x00317DF8 */
extern float   r2d_endWait317DFC;       /* 0x00317DFC */
extern float   r2d_endFade317E00;       /* 0x00317E00 */
extern float   r2e_frameSeconds;        /* 0x0042C85C */
extern uint8_t m1_snd3E1270[];          /* 0x003E1270 */
int   sub_00036D50(void);               /* fade status bits */
R2dEndNode *sub_000EC620(void);
int   sub_000EC670(int comp);
void  r2d_StageLinkFree(R2dStage *o, int i);
void  sub_00034B70(void);
void  sub_001060B0(void);
void  m1_EvRun0E4050(int kind, int id, int a, int b, int c);
void  sub_00019000(void *snd, int v);
void  sub_0001AB00(void *snd, int a, int b, int c, int d);
void  m1_PlSetMode0D2A50(R2dPlayer *p, int mode);
void  rtc_PlayerEventA(int v);

/* 0x000E4C00: ending sequence for stage director 6. Step 0 fades out and moves on; step 1
   waits for the fade, then arms a wait; step 2 when the wait runs out removes every
   finished component, frees the links and slots, resets the player and the kind-3 id-9
   records, broadcasts the end event, stops the stage sound, sets the player mode, and fades
   back in (the wait keeps counting down each frame); step 3 waits for the fade-in.
   regargs: o=EBX. */
void r2d_StageEndStep(R2dStage *o)
{
    R2dEndNode *p;
    int i;
    int n;
    R2dEndRec *r;
    R2dSlot *s;
    if (o->key000 != 6)
        return;
    switch (o->step998) {
    case 0:
        sub_00036C00(1, 0, r2d_endFade317DF8);
        o->step998 = 1;
        return;
    case 1:
        if (sub_00036D50() & 4) {
            o->step998 = 2;
            o->wait99C = r2d_endWait317DFC;
        }
        return;
    case 2:
        if (0.0f >= o->wait99C) {
            p = sub_000EC620();
            while (p) {
                if (sub_000EC670(p->comp0C))
                    p = sub_000EC620();
                else
                    p = p->next0;
            }
            for (i = 0; i < 8; i++)
                r2d_StageLinkFree(o, i);
            s = o->slots86C;
            i = 5;
            do {
                if (s->p00)
                    sub_0001EB80(s->p00);
                s->p00 = 0;
                s++;
            } while (--i);
            sub_00034B70();
            sub_001060B0();
            sub_000D0200(&r2d_player, 0, 0);
            n = sub_000F3140(9);
            r = sub_0001D080(r2d_ctx->list1E8, 3, 9);
            if (r && n > 0) {
                do {
                    r->m30->i08 = -1;
                } while (--n);
            }
            m1_EvRun0E4050(3, 9, 0, 0, 0);
            sub_00019000(m1_snd3E1270, 2);
            sub_0001AB00(m1_snd3E1270, 2, 3, 0x3e, 0);
            m1_PlSetMode0D2A50(&r2d_player, 3);
            rtc_PlayerEventA(0);
            sub_00036C00(0, 0, r2d_endFade317E00);
            o->step998 = 3;
        }
        o->wait99C -= r2e_frameSeconds;
        return;
    case 3:
        if (sub_00036D50() & 2)
            o->step998 = 4;
        return;
    }
}

/* 0x000E1A60: fade the context fog values toward the stage targets. While time is left the
   values close the remaining gap in proportion to the time this frame leaves; when it runs
   out they snap to the targets and the fade is turned off (-1). Nothing runs while the fade
   length is negative. regargs: o=EAX. */
void r2d_StageFogFade(R2dStage *o)
{
    float left = o->f798;
    float t = left - r2e_frameSeconds;
    float k;
    if (!(o->f794 >= 0.0f))
        return;
    if (left > 0.0f && t > 0.0f) {
        k = 1.0f / left;
        r2d_ctx->fog1BC[0] = (r2d_ctx->fog1BC[0] - o->fogTo79C[0]) * k * t + o->fogTo79C[0];
        r2d_ctx->fog1BC[1] = (r2d_ctx->fog1BC[1] - o->fogTo79C[1]) * k * t + o->fogTo79C[1];
        r2d_ctx->fog1BC[2] = (r2d_ctx->fog1BC[2] - o->fogTo79C[2]) * k * t + o->fogTo79C[2];
        r2d_ctx->fog1BC[3] = (r2d_ctx->fog1BC[3] - o->fogTo79C[3]) * k * t + o->fogTo79C[3];
        r2d_ctx->fog1BC[4] = (r2d_ctx->fog1BC[4] - o->fogTo79C[4]) * k * t + o->fogTo79C[4];
        o->f798 -= r2e_frameSeconds;
        return;
    }
    r2d_ctx->fog1BC[0] = o->fogTo79C[0];
    r2d_ctx->fog1BC[1] = o->fogTo79C[1];
    r2d_ctx->fog1BC[2] = o->fogTo79C[2];
    r2d_ctx->fog1BC[3] = o->fogTo79C[3];
    r2d_ctx->fog1BC[4] = o->fogTo79C[4];
    o->f794 = -1.0f;
    o->f798 = -1.0f;
}
