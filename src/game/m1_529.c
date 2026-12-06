/* Area m1, file 529: timing game hit check (register-argument callers per docs/verification.md). Names inferred. */
#include <stdint.h>

typedef struct M1Note529 {                /* 0x1C bytes */
    int32_t  active00;                /* +0x00 */
    uint8_t  unk04[4];
    int32_t  start08;                 /* +0x08 */
    int32_t  end0C;                   /* +0x0C */
    uint32_t mask10;                  /* +0x10 accepted buttons */
    int32_t  fx14;                    /* +0x14 */
    uint8_t  unk18[4];
} M1Note529;

typedef struct M1Game529 {
    int32_t  state000;                /* +0x000 */
    uint8_t  unk004[0x41C - 4];
    int32_t  hits41C;                 /* +0x41C */
    float    score420;                /* +0x420 */
    int32_t  best424;                 /* +0x424 */
    uint8_t  unk428[0x430 - 0x428];
    M1Note529 notes430[8];            /* +0x430 */
    uint8_t  unk510[0x998 - 0x510];
    int32_t  n998;                    /* +0x998 */
    uint8_t  unk99C[0xA1C - 0x99C];
    int32_t  autoA1C;                 /* +0xA1C */
} M1Game529;

extern int32_t adc_413178;
extern uint8_t g_cheatFlags;
extern uint8_t g_stats[];
extern int32_t m1_comboBonus317E04[6];
int   r2d_FxPhase(int fx);
void  sub_000E8BB0(float t);
uint32_t a30_RecF0C(int pad);
uint32_t a30_RecF20(int pad);
void  r2c_FxStart(int fx, int mode);
void  r2d_StageSlotSetState(M1Game529 *o, int slot, int state);
void  Grade_AddExclamations(int n);
void  r1g_ComboRequest(int a, int b);
short a12_GetWord37EEBC(void);
void  a4c_SoundStartDefault(int id);
int   r2d_FxNearEnd(int fx);
int   Player_TakeDamage(void *p, int n);
void  sub_000E63A0(int v);

/* 0x000E6910: find the earliest live note of phases 3..6 (to judge) and of phases 1..6 (to time, scaled by mode
   0 / 2), then judge the first: phase 3 needs any button, 4/5 the note's own buttons (or the auto player's near-end
   test), 6 always misses. A hit counts, starts the note's effect, requests a combo and adds its bonus (best kept),
   returning 1; a miss resets the five slots, plays the miss sound, returns -1 and may end the game on damage.
   regargs: o=ESI. */
int m1_NoteJudgeE6910(M1Game529 *o)
{
    int ret = 0;
    int min1 = 0x7FFFFFFF, min2 = 0x7FFFFFFF;
    int idx2 = -1, idx1 = -1;
    int i, r;
    uint32_t btn;
    M1Note529 *e;
    int32_t *fx;
    int32_t *ps;
    float t;
    for (i = 0, ps = &o->notes430[0].start08; i < 8; i++, ps += sizeof(M1Note529) / 4) {
        e = (M1Note529 *)(ps - 2);      /* the original walks a pointer at +0x08 of each note */
        if (!e->active00)
            continue;
        switch (r2d_FxPhase(e->fx14)) {
        case 3: case 4: case 5: case 6:
            if (min1 > e->start08) {
                min1 = e->start08;
                idx1 = i;
            }
        case 1: case 2:
            if (min2 > e->start08) {
                min2 = e->start08;
                idx2 = i;
            }
        }
    }
    if (idx2 >= 0) {
        t = (float)(o->notes430[idx2].end0C - o->notes430[idx2].start08) * 0.03f;
        switch (adc_413178) {
        case 0: t = t + 3.0f; break;
        case 2: t = t * 0.9f; break;
        }
        sub_000E8BB0(t);
    }
    if (idx1 < 0)
        return ret;
    if (g_cheatFlags & 2)
        btn = 0;
    else
        btn = a30_RecF0C(0) | a30_RecF20(0);
    fx = &o->notes430[idx1].fx14;
    switch (r2d_FxPhase(*fx)) {
    case 3:
        if (!(btn & 0xF0F0))
            return ret;
        o->notes430[idx1].active00 = 0;
        r2c_FxStart(*fx, 1);
        for (i = 0; i < 5; i++)
            r2d_StageSlotSetState(o, i, 6);
        break;
    case 4: case 5:
        if (o->autoA1C == 0 && !(g_cheatFlags & 2)) {
            if (!(btn & 0xF0F0))
                return ret;
            if (btn & o->notes430[idx1].mask10) {
                o->hits41C++;
                o->notes430[idx1].active00 = 0;
                if (r2d_FxPhase(*fx) == 5) {
                    r2c_FxStart(*fx, 3);
                    Grade_AddExclamations(1);
                } else {
                    r2c_FxStart(*fx, 2);
                }
                r1g_ComboRequest(1, 1);
                r = a12_GetWord37EEBC();
                if (r >= 0 && r <= 5) {
                    o->score420 = (float)m1_comboBonus317E04[r] + o->score420;
                    if (r >= o->best424)
                        o->best424 = r;
                }
                a4c_SoundStartDefault(0x3B3);
                ret = 1;
                return ret;
            }
            o->notes430[idx1].active00 = 0;
            r2c_FxStart(*fx, 1);
            for (i = 0; i < 5; i++)
                r2d_StageSlotSetState(o, i, 6);
            break;
        }
        if (!r2d_FxNearEnd(*fx))
            return ret;
        o->hits41C++;
        o->notes430[idx1].active00 = 0;
        r2c_FxStart(*fx, 3);
        Grade_AddExclamations(1);
        r = a12_GetWord37EEBC();
        if (r >= 0 && r <= 5) {
            o->score420 = (float)m1_comboBonus317E04[r] + o->score420;
            if (r >= o->best424)
                o->best424 = r;
        }
        if (o->autoA1C != 2) {
            r1g_ComboRequest(1, 1);
            a4c_SoundStartDefault(0x3B3);
        }
        ret = 1;
        return ret;
    case 6:
        o->notes430[idx1].active00 = 0;
        for (i = 0; i < 5; i++)
            r2d_StageSlotSetState(o, i, 6);
        break;
    default:
        return ret;
    }
    r1g_ComboRequest(3, 0);
    a4c_SoundStartDefault(0x3A8);
    ret = -1;
    if (o->state000 == 6 && Player_TakeDamage(g_stats, 1) < 0) {
        o->n998 = 0;
        sub_000E63A0(6);
    }
    return ret;
}
