/* Area m1, file 21: actor input reactions. Names inferred. */
#include <stdint.h>

typedef struct M1Act150 {
    uint8_t  unk000[0xD4];
    int32_t  modeD4;           /* +0x0D4 */
    uint8_t  unk0D8[0xEC - 0xD8];
    int32_t  stateEC;          /* +0x0EC */
    uint8_t  unk0F0[0x150 - 0xF0];
    uint32_t flags150;         /* +0x150 */
    uint8_t  unk154[0x18C - 0x154];
    int32_t  swap18C;          /* +0x18C swapped confirm/cancel layout */
    uint8_t  unk190[0x1B8 - 0x190];
    int32_t  handler1B8;       /* +0x1B8 index into the 0xCDA00 handler list */
    uint8_t  unk1BC[0x1D8 - 0x1BC];
    int32_t  pick1D8;          /* +0x1D8 */
} M1Act150;
extern uint32_t r6g_keyMask41CD00[13];  /* 0x0041CD00 button mask per action */
void abc_SetState(M1Act150 *a, int state);

/* 0x000CC840: when idle, enters state 0x24 for buttons b in mask A or state
 * 0x28 for buttons a in mask B; 1 when started, else -1. */
int m1_ReactButtonsCC840(M1Act150 *o, uint32_t a, uint32_t b)
{
    if (o->stateEC != 0 || (o->flags150 & 1))
        return -1;
    if (b & r6g_keyMask41CD00[0]) {
        o->stateEC = 4;
        o->flags150 |= 0x800;
        abc_SetState(o, 0x24);
        return 1;
    }
    if (a & r6g_keyMask41CD00[1]) {
        o->stateEC = 4;
        o->flags150 |= 0x800;
        abc_SetState(o, 0x28);
        return 1;
    }
    return -1;
}

typedef struct M1Seq {
    uint32_t flags00;          /* +0x00 */
    int32_t  step04;           /* +0x04 */
    int32_t  ticks08;          /* +0x08 */
} M1Seq;
void sub_000A43C0(int slot, int fx);

/* 0x000AC9D0: tiny sequencer. cmd 0 clears, 1 arms (step 10), 3 finishes (step 0x14);
 * other commands tick; step 10 fires event 0x24 once. 0 when finished, else 1. */
int m1_SeqStepAC9D0(int cmd, M1Seq *s, int slot)
{
    if (cmd == 0) {
        s->flags00 = 0;
        s->step04 = 0;
        s->ticks08 = 0;
        return 1;
    }
    if (cmd == 1) {
        s->flags00 |= 1;
        s->step04 = 10;
        s->ticks08 = 0;
        return 1;
    }
    if (cmd == 3) {
        s->flags00 = 0;
        s->step04 = 0x14;
    }
    s->ticks08++;
    if (s->step04 == 10) {
        sub_000A43C0(slot, 0x24);
        s->step04++;
    } else if (s->step04 == 0x14) {
        s->flags00 = 0;
        s->step04 = 0;
        return 0;
    }
    return 1;
}

/* 0x000ADB60: twin of 0xAC9D0: arming sets flags 3 and step 10 fires fx 0x25. */
int m1_SeqStepADB60(int cmd, M1Seq *s, int slot)
{
    if (cmd == 0) {
        s->flags00 = 0;
        s->step04 = 0;
        s->ticks08 = 0;
        return 1;
    }
    if (cmd == 1) {
        s->flags00 |= 3;
        s->step04 = 10;
        s->ticks08 = 0;
        return 1;
    }
    if (cmd == 3) {
        s->flags00 = 0;
        s->step04 = 0x14;
    }
    s->ticks08++;
    if (s->step04 == 10) {
        sub_000A43C0(slot, 0x25);
        s->step04++;
    } else if (s->step04 == 0x14) {
        s->flags00 = 0;
        s->step04 = 0;
        return 0;
    }
    return 1;
}

void sub_000A42F0(int slot, int v);

/* 0x000AC8A0: twin of 0xAC9D0; step 10 resets the slot (0xA42F0 v=0) then fires fx 0x23. */
int m1_SeqStepAC8A0(int cmd, M1Seq *s, int slot)
{
    if (cmd == 0) {
        s->flags00 = 0;
        s->step04 = 0;
        s->ticks08 = 0;
        return 1;
    }
    if (cmd == 1) {
        s->flags00 |= 1;
        s->step04 = 10;
        s->ticks08 = 0;
        return 1;
    }
    if (cmd == 3) {
        s->flags00 = 0;
        s->step04 = 0x14;
    }
    s->ticks08++;
    if (s->step04 == 10) {
        sub_000A42F0(slot, 0);
        sub_000A43C0(slot, 0x23);
        s->step04++;
    } else if (s->step04 == 0x14) {
        s->flags00 = 0;
        s->step04 = 0;
        return 0;
    }
    return 1;
}

/* 0x000AC930: variant: step 10 fires fx 0x22 on slots 0x10, 0x12 and 0x14;
 * the sequence ends at step 11 or 0x14. */
int m1_SeqStepAC930(int cmd, M1Seq *s)
{
    if (cmd == 0) {
        s->flags00 = 0;
        s->step04 = 0;
        s->ticks08 = 0;
        return 1;
    }
    if (cmd == 1) {
        s->flags00 |= 1;
        s->step04 = 10;
        s->ticks08 = 0;
        return 1;
    }
    if (cmd == 3) {
        s->flags00 = 0;
        s->step04 = 0x14;
    }
    s->ticks08++;
    switch (s->step04) {
    case 10:
        sub_000A43C0(0x10, 0x22);
        sub_000A43C0(0x12, 0x22);
        sub_000A43C0(0x14, 0x22);
        s->step04++;
        break;
    case 11:
    case 0x14:
        s->flags00 = 0;
        s->step04 = 0;
        return 0;
    }
    return 1;
}

/* 0x000CC8C0: idle, unflagged actor: buttons in key mask 2 or 5 -> state 0xB,
 * mask 3 -> 0xC, mask 4 -> 0xD; then marks it busy (0x40000001).
 * regargs: o=ESI buttons=EAX */
void m1_ReactButtonsCC8C0(M1Act150 *o, uint32_t buttons)
{
    int st;
    if (o->flags150 & 0x80000001)
        return;
    if (o->stateEC != 0)
        return;
    if ((buttons & r6g_keyMask41CD00[2]) || (buttons & r6g_keyMask41CD00[5]))
        st = 0xB;
    else if (buttons & r6g_keyMask41CD00[3])
        st = 0xC;
    else if (buttons & r6g_keyMask41CD00[4])
        st = 0xD;
    else
        return;
    abc_SetState(o, st);
    o->flags150 |= 0x40000001;
}

typedef int (*M1ActHandler)(M1Act150 *o, uint32_t a, uint32_t b);
int  sub_000CD8D0(M1Act150 *o, uint32_t a, uint32_t b);
int  sub_000CCF60(M1Act150 *o, uint32_t a, uint32_t b);

/* 0x000CDA00: unless flagged 0xC0000000, runs the actor's current handler
 * (0xCD8D0, 0xCCF60 or 0xCC840); a positive result sets flag 1.
 * regargs: o=ESI a=EDX b=ECX */
void m1_RunHandlerCDA00(M1Act150 *o, uint32_t a, uint32_t b)
{
    M1ActHandler fns[3];
    fns[0] = sub_000CD8D0;
    fns[1] = sub_000CCF60;
    fns[2] = m1_ReactButtonsCC840;
    if (o->flags150 & 0xC0000000)
        return;
    if (fns[o->handler1B8](o, a, b) > 0)
        o->flags150 |= 1;
}


/* 0x000B6300: sequencer twin of 0xAC8A0 (step 10 resets the slot and fires fx 0x20).
 * regargs: cmd=EAX s=ESI slot=EDI */
int m1_SeqStepB6300(int cmd, M1Seq *s, int slot)
{
    if (cmd == 0) {
        s->flags00 = 0;
        s->step04 = 0;
        s->ticks08 = 0;
        return 1;
    }
    if (cmd == 1) {
        s->flags00 |= 1;
        s->step04 = 10;
        s->ticks08 = 0;
        return 1;
    }
    if (cmd == 3) {
        s->flags00 = 0;
        s->step04 = 0x14;
    }
    s->ticks08++;
    if (s->step04 == 10) {
        sub_000A42F0(slot, 0);
        sub_000A43C0(slot, 0x20);
        s->step04++;
    } else if (s->step04 == 0x14) {
        s->flags00 = 0;
        s->step04 = 0;
        return 0;
    }
    return 1;
}

typedef struct M1Pad4C {
    uint32_t pressed00;        /* +0x00 (0x0042CA34 for pad 0) */
    uint32_t held04;           /* +0x04 */
    uint8_t  unk08[0x4C - 8];
} M1Pad4C;
extern M1Pad4C  m1_pads42CA34[4];      /* 0x0042CA34 */
extern uint32_t aa0_flags420010;       /* 0x00420010 */
extern int32_t  m1_gameMode41FF94;     /* 0x0041FF94 */
int sub_0019BE60(int k);

/* 0x000CCD60: key mask k on pad p (pressed when edge is set, else held), or 0 while
 * input is blocked (flags 0x82006, game modes 2/4/5, or system key 0x4101). */
uint32_t m1_PadKeyCCD60(int p, int k, int edge)
{
    if (aa0_flags420010 & 0x82006)
        return 0;
    if (m1_gameMode41FF94 == 2 || m1_gameMode41FF94 == 4 || m1_gameMode41FF94 == 5)
        return 0;
    if (sub_0019BE60(0x4101))
        return 0;
    if (edge == 0)
        return m1_pads42CA34[p].held04 & r6g_keyMask41CD00[k];
    return m1_pads42CA34[p].pressed00 & r6g_keyMask41CD00[k];
}

extern uint32_t *m1_padMasks2C4AE8;    /* 0x002C4AE8 */

/* 0x000CC430: default key masks for the 13 actions; action 6 then takes the pad
 * table's entry 5. */
void m1_DefaultKeysCC430(void)
{
    r6g_keyMask41CD00[0] = 0x80;
    r6g_keyMask41CD00[6] = 0x40;
    r6g_keyMask41CD00[7] = 2;
    r6g_keyMask41CD00[8] = 4;
    r6g_keyMask41CD00[9] = 8;
    r6g_keyMask41CD00[10] = 1;
    r6g_keyMask41CD00[4] = 0x2000;
    r6g_keyMask41CD00[3] = 0x8000;
    r6g_keyMask41CD00[11] = 0x10;
    r6g_keyMask41CD00[5] = 0x4000;
    r6g_keyMask41CD00[12] = 0x80;
    r6g_keyMask41CD00[1] = 0x10;
    r6g_keyMask41CD00[2] = 0x1000;
    r6g_keyMask41CD00[6] = m1_padMasks2C4AE8[5];
}

typedef struct M1Seq2 {
    uint32_t flags00;          /* +0x00 */
    int32_t  step04;           /* +0x04 */
} M1Seq2;
int  sub_000D9A70(int ev);
void sub_000A4410(int slot, int v);
void sub_000A2D40(int slot, int v);
void sub_000A2D70(int slot, int v);
void sub_000A2CC0(int slot, int v);

/* 0x000AAA90: two-step sequencer: cmd 0 clears, 1 arms (step 10), 3 stops; at step
 * 10, if event 0xCC has happened, resets slots 5/6 and restyles slot 5; then step
 * 0x14 ends the sequence. 0 when ended, else 1. */
int m1_SeqStepAAA90(int cmd, M1Seq2 *s)
{
    if (cmd == 0) {
        s->flags00 = 0;
        s->step04 = 0;
        return 1;
    }
    if (cmd == 1) {
        s->flags00 |= 1;
        s->step04 = 10;
        return 1;
    }
    if (cmd == 3) {
        s->flags00 = 0;
        s->step04 = 0;
        return 0;
    }
    if (s->step04 == 10) {
        if (sub_000D9A70(0xCC)) {
            sub_000A4410(5, 0);
            sub_000A4410(6, 0);
            sub_000A2D40(5, 0x20);
            sub_000A2D70(5, 1);
            sub_000A2CC0(5, 0x80);
        }
        s->step04 = 0x14;
    } else if (s->step04 == 0x14) {
        s->flags00 = 0;
        s->step04 = 0;
        return 0;
    }
    return 1;
}

void sub_000A3690(int slot, int a);
void sub_000A3480(int slot, int a, int b);

/* Door/switch sequencers 0xB6740 family: cmd 0 clears, 1 arms (step 10), 3 stops;
 * at step 10, if event ev happened, opens (slot a off, slot b on, restyle a),
 * otherwise closes (a on, b off, reset a); step 0x14 ends. 0 when ended, else 1. */
#define M1_DOOR_SEQ(name, ev, a, b) \
int name(int cmd, M1Seq2 *s) \
{ \
    if (cmd == 0) { s->flags00 = 0; s->step04 = 0; return 1; } \
    if (cmd == 1) { s->flags00 |= 1; s->step04 = 10; return 1; } \
    if (cmd == 3) { s->flags00 = 0; s->step04 = 0; return 0; } \
    if (s->step04 == 10) { \
        if (sub_000D9A70(ev)) { \
            sub_000A4410(a, 0); \
            sub_000A4410(b, 1); \
            sub_000A2D40(a, 0x20); \
            sub_000A2CC0(a, 0x10000000); \
            s->step04 = 0x14; \
            return 1; \
        } \
        sub_000A4410(a, 1); \
        sub_000A4410(b, 0); \
        sub_000A3690(a, 0); \
        sub_000A3480(a, 0, 1); \
        sub_000A43C0(a, 2); \
        s->step04 = 0x14; \
    } else if (s->step04 == 0x14) { \
        s->flags00 = 0; \
        s->step04 = 0; \
        return 0; \
    } \
    return 1; \
}
M1_DOOR_SEQ(m1_DoorSeqB6740, 0x36, 1, 2)   /* 0x000B6740 */
M1_DOOR_SEQ(m1_DoorSeqB6840, 0xC3, 5, 6)   /* 0x000B6840 */
M1_DOOR_SEQ(m1_DoorSeqB6950, 0xC2, 3, 4)   /* 0x000B6950 */
M1_DOOR_SEQ(m1_DoorSeqBAB90, 0xD6, 2, 3)   /* 0x000BAB90 */

/* 0x000BA630: two-step sequencer: at step 10, if event 0xD1 happened, turns slots 7
 * and 8 off and restyles slot 7 (0x20, 0x80); step 0x14 ends. */
int m1_SeqStepBA630(int cmd, M1Seq2 *s)
{
    if (cmd == 0) { s->flags00 = 0; s->step04 = 0; return 1; }
    if (cmd == 1) { s->flags00 |= 1; s->step04 = 10; return 1; }
    if (cmd == 3) { s->flags00 = 0; s->step04 = 0; return 0; }
    if (s->step04 == 10) {
        if (sub_000D9A70(0xD1)) {
            sub_000A4410(7, 0);
            sub_000A4410(8, 0);
            sub_000A2D40(7, 0x20);
            sub_000A2CC0(7, 0x80);
        }
        s->step04 = 0x14;
    } else if (s->step04 == 0x14) {
        s->flags00 = 0;
        s->step04 = 0;
        return 0;
    }
    return 1;
}

typedef struct M1Seq3 {
    uint32_t flags00;          /* +0x00 */
    int32_t  step04;           /* +0x04 */
    int32_t  f08;              /* +0x08 */
} M1Seq3;
void sub_000A5450(int i);

/* 0x000BA020: sequencer ending at step 0x63: at step 10, if event 0x14B happened,
 * runs 0xA5450 for 0..3. cmd 3 jumps to the end step. */
int m1_SeqStepBA020(int cmd, M1Seq3 *s)
{
    if (cmd == 0) {
        s->flags00 = 0;
        s->step04 = 0;
        s->f08 = 0;
        return 1;
    }
    if (cmd == 1) {
        s->flags00 |= 1;
        s->step04 = 10;
        s->f08 = -1;
        return 1;
    }
    if (cmd == 3) {
        s->flags00 = 0;
        s->step04 = 0x63;
    }
    if (s->step04 == 10) {
        if (sub_000D9A70(0x14B)) {
            sub_000A5450(0);
            sub_000A5450(1);
            sub_000A5450(2);
            sub_000A5450(3);
        }
        s->step04 = 0x63;
    } else if (s->step04 == 0x63) {
        s->flags00 = 0;
        s->step04 = 0;
        return 0;
    }
    return 1;
}

extern uint8_t  m1_stats41FEC0[];
extern uint8_t *g_playerObj;
extern int32_t  m1_level413178;        /* 0x00413178 */
extern int32_t  m1_fxKind2E59F0[];     /* 0x002E59F0 effect argument per level */
extern uint8_t  m1_snd3E1270[];
extern float    m1_fps42C964;
void  sub_000A2D10(int slot, int v);
void  sub_000A2CA0(int slot, int v);
void  sub_000A2DD0(int slot, int a, int b);
void  sub_000A2E10(int slot, int v);
int   sub_000D9AB0(int ev);
int   sub_000D9B30(int ev);
void  PlayerObj_SetFlags(void *st, int a, int b);
void  sub_000D1D00(void *st);
void  sub_000CF4E0(void *st);
void  sub_000CF3F0(void *st, int a, int b);
void  sub_0019BE90(int k);
void  sub_0019BEB0(int k);
uint8_t *m1_SlotGet0A4290(int i);
void  sub_000F5D40(void *d, const void *s);
float sub_001B2730(const float *a, const float *b);
int   m1_FxAdd0C4DF0(int unused, int kind, float c0, int arg, float c2, float c3, float c1,
                     const float *src, const float *v1, const float *v2);
void  sub_000A4340(int slot, int v);
int   sub_000A4370(int slot);
void  sub_00019000(void *s, int v);
void  sub_0001AB00(void *s, int a, int b, int c, int d);

/* 0x000B6A60: twin-gate sequencer (slots 8 and 9, lever 7). Step 10: with event 0xF3 just
 * sets the lever; else turns both gates off and, with event 0x27, opens them (0x20,
 * 0x10000000), or closes them, resets the lever and raises event 0xB1. Step 11: once event
 * 0x27 is set, flags the player and plays cue 3; while waiting, sparkles each gate within 50
 * of the player. Step 12 pulls the lever, 13 waits for it and plays the cue and opens gate 8
 * for 4 seconds, 14 clears event 0xB1 and waits a second, 15 ends the cue. Step 0x14 ends. */
int m1_GateSeqB6A60(int cmd, M1Seq *s)
{
    float a[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    float b[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    float c[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    int k;
    if (cmd == 0) {
        s->flags00 = 0;
        s->step04 = 0;
        s->ticks08 = 0;
        return 1;
    }
    if (cmd == 1) {
        s->flags00 |= 1;
        s->step04 = 10;
        s->ticks08 = 0;
        return 1;
    }
    if (cmd == 3) {
        s->flags00 = 0;
        s->step04 = 0x14;
    }
    switch (s->step04) {
    case 10:
        if (sub_000D9A70(0xF3)) {
            sub_000A42F0(7, 2);
            s->step04 = 0x14;
            return 1;
        }
        sub_000A4410(8, 0);
        sub_000A4410(9, 0);
        if (sub_000D9A70(0x27)) {
            sub_000A2D40(8, 0x20);
            sub_000A2D40(9, 0x20);
            sub_000A2CC0(8, 0x10000000);
            sub_000A2CC0(9, 0x10000000);
            sub_000A42F0(7, 2);
            s->step04 = 0x14;
            return 1;
        }
        sub_000A2D10(8, 0x20);
        sub_000A2D10(9, 0x20);
        sub_000A2CA0(8, 0x10000000);
        sub_000A2CA0(9, 0x10000000);
        sub_000A5450(9);
        sub_000A42F0(7, 0);
        sub_000A2DD0(7, 0, 0);
        sub_000D9AB0(0xB1);
        s->step04++;
        return 1;
    case 11:
        if (sub_000D9A70(0x27)) {
            PlayerObj_SetFlags(m1_stats41FEC0, 2, 0);
            sub_000D1D00(m1_stats41FEC0);
            sub_0019BE90(3);
            s->step04++;
        }
        k = m1_fxKind2E59F0[m1_level413178];
        sub_000F5D40(a, m1_SlotGet0A4290(8) + 0x70);
        a[1] -= 15.0f;
        if (50.0f >= sub_001B2730((float *)(g_playerObj + 0x60), a))
            m1_FxAdd0C4DF0(0, 3, 1.0f, k, 10.0f, 0.0f, 10.0f, a, c, b);
        sub_000F5D40(a, m1_SlotGet0A4290(9) + 0x70);
        a[1] -= 15.0f;
        if (50.0f >= sub_001B2730((float *)(g_playerObj + 0x60), a))
            m1_FxAdd0C4DF0(0, 3, 1.0f, k, 10.0f, 0.0f, 10.0f, a, c, b);
        return 1;
    case 12:
        sub_000A4340(7, 1);
        s->step04++;
        return 1;
    case 13:
        if (!sub_000A4370(7))
            return 1;
        sub_00019000(m1_snd3E1270, 3);
        sub_0001AB00(m1_snd3E1270, 3, 2, 2, 1);
        sub_000A2D40(8, 0x20);
        sub_000A2CC0(8, 0x10000000);
        sub_000A2E10(7, 0);
        s->ticks08 = (int)(__int64)(m1_fps42C964 * 4.0);
        s->step04++;
        return 1;
    case 14:
        if (--s->ticks08 > 0)
            return 1;
        sub_000D9B30(0xB1);
        s->step04++;
        s->ticks08 = (int)m1_fps42C964;
        return 1;
    case 15:
        if (--s->ticks08 > 0)
            return 1;
        sub_00019000(m1_snd3E1270, 1);
        sub_000CF4E0(m1_stats41FEC0);
        sub_000CF3F0(m1_stats41FEC0, 2, 0);
        sub_0019BEB0(3);
        s->step04 = 0x14;
        return 1;
    case 0x14:
        s->flags00 = 0;
        s->step04 = 0;
        return 0;
    }
    return 1;
}
