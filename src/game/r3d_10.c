/* Area r3d: three-object stage sequence (0x001800F0). Names inferred. */
#include "r3d.h"

/* View of the three stage objects at 0x003FE050 (only touched fields). */
typedef struct R3dStgObj10 {
    uint8_t  unk00[0x0C];
    uint32_t flags0C;          /* +0x0C */
    uint32_t flags10;          /* +0x10 */
    uint8_t  unk14[0x20 - 0x14];
    uint8_t *sub20;            /* +0x20, flags at +0x90 */
    uint8_t  unk24[0x30 - 0x24];
    void    *anim30;           /* +0x30 */
} R3dStgObj10;
typedef struct R3dLink10 { uint8_t unk00[0x50]; int32_t busy50; } R3dLink10;
typedef struct R3dPose10 { float v[4]; uint8_t unk10[0x58 - 0x10]; } R3dPose10;
extern float     m1_stageTime3FE098;     /* 0x003FE098 */
extern float     m1_markSize3FE09C[6];   /* 0x003FE09C per-stage hit points */
extern uint32_t  b7c_slots3FE068[6];     /* 0x003FE068 */
extern int32_t   m1_stageIds3FE080[6];   /* 0x003FE080 */
extern int32_t   m1_stage3FE064;         /* 0x003FE064 current stage index */
extern int32_t   m1_recs3FE0C0_18;       /* 0x003FE0D8 */
extern R3dPose10 r3d_pose3FE0E4[3];      /* 0x003FE0E4 */
void  r3b_Enter17F280(R3dStgObj10 *o, int mode);   /* o in ESI */
void *m1_SlotObj0A42A0(int id);
void  m1_TurretDrive17F4A0(void);
void  m1_TurretTurn17F860(void);
void  m1_StagePiece17F2A0(void);
int   m1_FxSpawn0A57C0(int id, float *a, float *b);
void  sub_000A43C0(int who, int anim);
void  r3d_ResetStage17F7E0(void);

#define OBJ(i) ((R3dStgObj10 *)r3d_objs3FE050[i])

/* 0x001800F0: run the three-object stage sequence (state 0x003FE060, stage
   index 0x003FE064, timer 0x003FE05C).  1: enter mode 1; 2: after 1.5 s show
   piece 0x15 and start the stage slot; 3: wait for the slot; 4: when all
   links are idle and piece 0x15 is ready, enter mode 2 (and volley) or 4;
   5: drive the turret until the stage's hit points run out (spawn effect
   0xE1, state 8) or 4 s pass / game mode 6 (state 6); 6: turn, after 0.5 s
   play animation 0xE; 7/9: when everything is idle reset the stage (two
   copies in the original); 8: pose
   the objects, run the piece timer, then animation 3 and AI goto.  A bad
   stage index resets at once. */
void r3d_StageRun1800F0(void)
{
    float p[4], q[4];
    R3dLink10 *l;
    int i, k, id;

    if (b7c_stage3FE060 == 0)
        return;
    if (m1_stage3FE064 < 0 || m1_stage3FE064 >= 6) {
        volatile int z;          /* dead store: keeps this reset call apart */
        r3d_ResetStage17F7E0();  /* from the identical one in the switch     */
        z = 1;
        return;
    }
    switch (b7c_stage3FE060) {
    case 1:
        for (i = 0; i < 3; i++)
            r3b_Enter17F280(OBJ(i), 1);
        r3d_f3FE05C = 0.0f;
        b7c_stage3FE060 = 2;
        return;
    case 2:
        if (r3d_f3FE05C > 1.5f) {
            sub_0001D610(m1_SlotObj0A42A0(0x15));
            sub_000A4290(m1_stage3FE064 + 8)->i40 = 2;
            b7c_stage3FE060 = 3;
            return;
        }
        break;
    case 3:
        if (sub_000A4290(m1_stage3FE064 + 8)->i40 != 5)
            return;
        sub_000A4290(0x15)->i40 = 2;
        b7c_stage3FE060 = 4;
        return;
    case 4:
        for (i = 0; i < 3; i++) {
            l = (R3dLink10 *)sub_0001D960(OBJ(i), 6);
            if (l == 0 || l->busy50 != 0)
                return;
        }
        k = ((R3cGame *)sub_000E0770())->i324;
        if (sub_000A4290(0x15)->i40 != 5)
            return;
        for (i = 0; i < 3; i++) {
            if (k != 1)
                r3b_Enter17F280(OBJ(i), 4);
            else {
                r3b_Enter17F280(OBJ(i), 2);
                sub_0017F390();
            }
        }
        b7c_stage3FE060 = 5;
        m1_stageTime3FE098 = 0.0f;
        r3d_f3FE05C = 0.0f;
        return;
    case 5:
        k = ((R3cGame *)sub_000E0770())->i324;
        m1_TurretDrive17F4A0();
        if (m1_markSize3FE09C[m1_stage3FE064] <= 0.0f) {
            q[0] = 0.0f; q[1] = 0.0f; q[2] = 0.0f; q[3] = 1.0f;
            p[0] = 0.0f; p[1] = 0.0f; p[2] = 0.0f; p[3] = 1.0f;
            r3d_f3FE05C = 0.0f;
            b7c_stage3FE060 = 8;
            b7c_slots3FE068[m1_stage3FE064] |= 2;
            for (i = 0; i < 3; i++) {
                R3dStgObj10 *o = OBJ(i);
                r3b_Enter17F280(o, 3);
                o->flags0C &= ~0x20u;
                o->flags10 |= 0x4D;
                *(uint32_t *)(o->sub20 + 0x90) &= ~0x40u;
            }
            m1_recs3FE0C0_18 = 0;
            sub_000A4290(0x15)->i40 = 3;
            id = m1_FxSpawn0A57C0(0xE1, q, p);
            if (id < 0)
                return;
            sub_000A43C0(id, 0x44);
            m1_stageIds3FE080[m1_stage3FE064] = id;
            return;
        }
        if (m1_stageTime3FE098 > 4.0f || k == 6) {
            for (i = 0; i < 3; i++) {
                R3dStgObj10 *o = OBJ(i);
                o->flags10 |= 0x4D;
                o->flags0C &= ~0x20u;
                sub_000832D0(o->anim30, 5);
                r3b_Enter17F280(o, 0);
            }
            m1_recs3FE0C0_18 = 0;
            b7c_stage3FE060 = 6;
            r3d_f3FE05C = 0.0f;
            return;
        }
        m1_stageTime3FE098 += r3c_frameSeconds;
        return;
    case 6:
        m1_TurretTurn17F860();
        if (r3d_f3FE05C > 0.5f) {
            for (i = 0; i < 3; i++)
                sub_000832D0(OBJ(i)->anim30, 0xE);
            sub_000A4290(m1_stage3FE064 + 8)->i40 = 3;
            sub_000A4290(0x15)->i40 = 3;
            b7c_stage3FE060 = 7;
            return;
        }
        break;
    case 7:
        m1_TurretTurn17F860();
        if (!sub_000F5D00(m1_SlotObj0A42A0(0x15)))
            return;
        if (!sub_000F5D00(m1_SlotObj0A42A0(m1_stage3FE064 + 8)))
            return;
        for (i = 0; i < 3; i++)
            if (!sub_000F5D00(OBJ(i)))
                return;
        r3d_ResetStage17F7E0();
        return;
    case 8:
        {
            R3cObj **pp;
            R3dPose10 *ps = r3d_pose3FE0E4;
            for (pp = r3d_objs3FE050; pp < &r3d_objs3FE050[3]; pp++, ps++)
                sub_000F5D40((uint8_t *)sub_0001D0F0(*pp, 1) + 0x30, ps);
        }
        if (m1_stageTime3FE098 < 4.08f)
            m1_stageTime3FE098 += r3c_frameSeconds;
        if (!(b7c_slots3FE068[m1_stage3FE064] & 1)) {
            if (r3d_f3FE05C > 1.675f)
                m1_StagePiece17F2A0();
            else
                r3d_f3FE05C += r3c_frameSeconds;
        }
        for (i = 0; i < 3; i++)
            if (!sub_000F5D00(OBJ(i)))
                return;
        for (i = 0; i < 3; i++) {
            R3dStgObj10 *o = OBJ(i);
            sub_000832D0(o->anim30, 3);
            l = (R3dLink10 *)sub_0001D960(o, 6);
            if (l)
                sub_00113040(o, l, 0);
        }
        sub_000A4290(m1_stage3FE064 + 8)->i40 = 4;
        b7c_stage3FE060 = 9;
        return;
    case 9:
        if (!sub_000F5D00(m1_SlotObj0A42A0(0x15)))
            return;
        if (!sub_000F5D00(m1_SlotObj0A42A0(m1_stage3FE064 + 8)))
            return;
        for (i = 0; i < 3; i++)
            if (!sub_000F5D00(OBJ(i)))
                return;
        r3d_ResetStage17F7E0();
        return;
    default:
        r3d_ResetStage17F7E0();
        return;
    }
    r3d_f3FE05C += r3c_frameSeconds;
}
