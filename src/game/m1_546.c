/* Area m1, file 546: stage start-up script (0xE5D50). Names inferred. */
#include <stdint.h>

/* Slot object returned by 0xA42A0; +0x20 is its scene node. */
typedef struct M1SlotObj546 { uint8_t unk00[0x20]; void *node20; } M1SlotObj546;

extern int32_t  m1_stage3F0758;          /* 0x003F0758 (start of the stage record) */
extern int32_t  m1_unloadFlag3F0A78;
extern int32_t  m1_stageScale317B80[];   /* 0x00317B80 per stage */
extern int32_t  m1_stageMusic317B9C[];   /* 0x00317B9C per stage */
extern uint8_t  m1_snd3E1270[];
extern int8_t   m1_lang413145;
extern int32_t  m1_g3F0A58, m1_g3F0A5C, m1_g3F0A60, m1_g3F0A64;
extern uint8_t  m1_stats41FEC0[];

void  sub_000E3820(int32_t *stage);
void  r2d_StageMarkTracks(int32_t *stage);
void  rtc_SetScale(int32_t v);
void  sub_000BCA50(int a);
void  sub_00019000(void *list, int a);
void  sub_0001AB00(void *list, int a, int b, int c, int d);
void  sub_00038FA0(void);
void  sub_000E3A20(int32_t *stage, int lang);
void *m1_SpawnKindED630(int a, int b, const void *c, const void *d, int e);
void  sub_000CF0D0(void);
int   sub_000E5C30(int32_t *stage);
void  sub_000F4040(void);
void  sub_000A5450(int k);
M1SlotObj546 *m1_SlotObj0A42A0(int k);
void  r4_NodeDetach(void *node);
void  r4_NodeAttach(void *parent, void *node);
void *sub_0001D0F0(M1SlotObj546 *o, int k);
void  sub_000A43C0(int k, int v);
void  sub_00179140(void);
void  sub_0017EF30(void);
void  sub_0019BE90(int a);
void  r2b_SetMode(int a);
int   Stats_Get(void *s, int k);
void  aab_StatD1E10(void *s, int a, int v);
void  sub_00026280(int a, int b);

/* Moves slot object k under joint 1 of the base object. */
#define M1_LINK546(k) \
    q = m1_SlotObj0A42A0(k); \
    r4_NodeDetach(q->node20); \
    r4_NodeAttach(sub_0001D0F0(base, 1), q->node20)

/* 0x000E5D50: set up the current stage: layers, tracks, scale, music, language
   animations, then the stage's spawns (stage 4 also re-parents its slot objects to the
   base object), and record the stage's next mode at 0x3F0A64. */
void m1_StageStartE5D50(void)
{
    M1SlotObj546 *base, *q;

    sub_000E3820(&m1_stage3F0758);
    r2d_StageMarkTracks(&m1_stage3F0758);
    m1_unloadFlag3F0A78 = 1;
    rtc_SetScale(m1_stageScale317B80[m1_stage3F0758]);
    sub_000BCA50(3);
    sub_00019000(m1_snd3E1270, 2);
    sub_0001AB00(m1_snd3E1270, 2, 3, m1_stageMusic317B9C[m1_stage3F0758], 0);
    sub_00038FA0();
    sub_000E3A20(&m1_stage3F0758, m1_lang413145);
    m1_g3F0A58 = 1;
    m1_g3F0A5C = 1;
    m1_g3F0A60 = 2;
    switch (m1_stage3F0758) {
    case 0:
        m1_SpawnKindED630(3, 0, 0, 0, 0);
        m1_g3F0A64 = 3;
        break;
    case 1:
        m1_SpawnKindED630(3, 1, 0, 0, 0);
        m1_SpawnKindED630(4, 3, 0, 0, 0);
        m1_g3F0A64 = 4;
        break;
    case 2:
        m1_SpawnKindED630(3, 6, 0, 0, 0);
        sub_000F4040();
        m1_g3F0A64 = 8;
        break;
    case 3:
        m1_SpawnKindED630(3, 0xA, 0, 0, 0);
        m1_SpawnKindED630(3, 3, 0, 0, 0);
        m1_SpawnKindED630(3, 4, 0, 0, 0);
        m1_SpawnKindED630(3, 5, 0, 0, 0);
        m1_g3F0A64 = 1;
        break;
    case 4:
        sub_000A5450(0x14);
        sub_000A5450(0x16);
        base = m1_SlotObj0A42A0(0);
        M1_LINK546(1);
        M1_LINK546(0xE);
        M1_LINK546(0xF);
        M1_LINK546(0x10);
        M1_LINK546(0x11);
        M1_LINK546(0x12);
        M1_LINK546(0x13);
        M1_LINK546(0x15);
        sub_000A43C0(0x15, 0x42);
        sub_00179140();
        sub_0017EF30();
        M1_LINK546(2);
        M1_LINK546(3);
        M1_LINK546(4);
        M1_LINK546(5);
        M1_LINK546(6);
        M1_LINK546(7);
        M1_LINK546(8);
        M1_LINK546(9);
        M1_LINK546(0xA);
        M1_LINK546(0xB);
        M1_LINK546(0xC);
        M1_LINK546(0xD);
        sub_000A43C0(8, 0x43);
        sub_000A43C0(9, 0x43);
        sub_000A43C0(0xA, 0x43);
        sub_000A43C0(0xB, 0x43);
        sub_000A43C0(0xC, 0x43);
        sub_000A43C0(0xD, 0x43);
        m1_SpawnKindED630(4, 0x13, 0, 0, 0);
        m1_SpawnKindED630(3, 7, 0, 0, 0);
        m1_g3F0A64 = 9;
        sub_000A43C0(0, 0x40);
        break;
    case 5:
        m1_SpawnKindED630(3, 8, 0, 0, 0);
        m1_g3F0A64 = 0xA;
        break;
    case 6:
        sub_0019BE90(0x2000);
        r2b_SetMode(0);
        aab_StatD1E10(m1_stats41FEC0, 1, Stats_Get(m1_stats41FEC0, 0));
        sub_00026280(Stats_Get(m1_stats41FEC0, 0), Stats_Get(m1_stats41FEC0, 0));
        m1_SpawnKindED630(3, 9, 0, 0, 0);
        m1_g3F0A64 = 0xB;
        break;
    }
    sub_000CF0D0();
    sub_000E5C30(&m1_stage3F0758);
}
