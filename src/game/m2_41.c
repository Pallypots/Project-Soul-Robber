/* Area m2, file 41: save game screen step (0x00056A40). Names inferred. */
#include <stdint.h>
#include <intrin.h>

/* Per-file view of the save/load work area (0x003E3934). */
typedef struct M2sSave {
    uint8_t  unk000000[0x1204A0];
    int32_t  dirty1204A0;
    uint8_t  unk1204A4[0x122AB0 - 0x1204A4];
    uint32_t head122AB0[5][0x20];      /* per-slot save headers (0x80 bytes) */
    int32_t  state122D30[5];           /* per-slot state: 1 = empty, 2 = damaged */
} M2sSave;

extern M2sSave  *m1_save3E3934;
extern uint32_t *a3c_g2C4AE8;           /* [0] accept, [1] cancel button masks */
extern int32_t   m2_step3E3958;         /* screen step */
extern int32_t   m2_choice3E395C;       /* yes/no cursor */
extern int32_t   m2_slot3E3960;         /* selected slot */
extern int32_t   m2_msgFlag3E3964;
extern int32_t   m2_msg3E3974;          /* message shown */
extern float     m2_timer3E3978;
extern uint8_t  *m2_src3E397C;          /* loaded data (header at +0x200) */
extern int32_t   m2_g3E3988;
extern int32_t   m2_slot3E398C;
extern int32_t   m2_g3E3990;
extern int32_t   m2_cursor3E3998;       /* -1 none, 0 yes/no, 1 progress */
extern int32_t   m2_device3E393C;
extern int32_t   m2_done3E3910;

uint32_t sub_0004ECD0(int pad);
uint32_t sub_0004ECE0(int pad);
uint32_t sub_0004ECF0(int pad);
uint32_t sub_0004ED00(int pad);
uint32_t sub_0004ED20(int pad);
uint32_t sub_0004ED40(int pad);
void     sub_00048AF0(int sound);
int      m1_LoadStep0568C0(void);
int      r1h_SlotSelect(void);
int      m1_YesNo054D50(void);
int      m1_SaveStep056800(void);
int      r1e_PadDecide(void);
void     m1_SysCall1A88D0(void);
uint64_t sub_001A9750(void);            /* free bytes on the device */
void     r1e_MsgShow(int i, int id);

/* 0x00056A40: one frame of the save screen: confirm saving, pick a slot
   (checking free space), confirm overwrite, write the save and report the
   result; then shows the message for the new step. Returns 1 once the
   player leaves the finished screen. */
int m2_SaveStep56A40(void)
{
    int ret = 0, r, m;
    volatile int b;          /* keeps the original's sbb/setne selects */
    uint32_t trg, rep;

    sub_0004ECD0(0);
    trg = sub_0004ECE0(0);
    rep = sub_0004ECF0(0);
    sub_0004ED00(0);
    trg |= sub_0004ED20(0);
    rep |= sub_0004ED40(0);
    m2_cursor3E3998 = -1;
    switch (m2_step3E3958) {
    case 0:
        m2_g3E3990 = 0;
        if (rep & 0xA000) {
            m2_choice3E395C = 1 - m2_choice3E395C;
            sub_00048AF0(0);
        } else if (trg & a3c_g2C4AE8[0]) {
            if (m2_choice3E395C == 0) {
                m2_timer3E3978 = 12.0f;
                m2_step3E3958 = 1;
                sub_00048AF0(1);
            } else {
                m2_step3E3958 = 6;
                sub_00048AF0(1);
            }
        } else if (trg & a3c_g2C4AE8[1]) {
            m2_step3E3958 = 6;
            sub_00048AF0(2);
        }
        break;
    case 1:
        switch (m1_LoadStep0568C0()) {
        case 1:
            m2_g3E3990 = 1;
            m2_step3E3958 = 2;
            break;
        case 2:
            m2_step3E3958 = 8;
            break;
        }
        break;
    case 2:
        r = r1h_SlotSelect();
        if (r == 1) {
            if (m1_save3E3934->state122D30[m2_slot3E3960] == 2 && sub_001A9750() < 0xC000)
                m2_step3E3958 = 8;
            else
                m2_step3E3958 = 3;
        } else if (r == 2) {
            m2_step3E3958 = 0;
        }
        break;
    case 3:
        r = m1_YesNo054D50();
        if (r == 1)
            m2_step3E3958 = 4;
        else if (r == 2)
            m2_step3E3958 = 2;
        break;
    case 4:
        switch (m1_SaveStep056800()) {
        case 1:
            __movsd((unsigned long *)m1_save3E3934->head122AB0[m2_slot3E3960],
                    (unsigned long *)(m2_src3E397C + 0x200), 0x20);   /* copy the 0x80-byte header */
            m1_save3E3934->state122D30[m2_slot3E3960] = 0;
            m2_step3E3958 = 5;
            break;
        case 2:
            m2_step3E3958 = 9;
            break;
        }
        break;
    case 5:
        if (trg & a3c_g2C4AE8[0]) {
            ret = 1;
            m2_done3E3910 = 1;
        }
        break;
    case 6:
        r = m1_YesNo054D50();
        if (r == 1)
            ret = 1;
        else if (r == 2)
            m2_step3E3958 = 0;
        break;
    case 8:
        r = r1e_PadDecide();
        if (r == 1)
            m2_step3E3958 = 0;
        else if (r == 2)
            m1_SysCall1A88D0();
        break;
    case 9:
        if (trg & a3c_g2C4AE8[0])
            m2_step3E3958 = 0;
        break;
    }
    m2_cursor3E3998 = -1;
    switch (m2_step3E3958) {
    case 0:
        m = 0;
        break;
    case 1:
        m2_cursor3E3998 = 0;
        m = 1;
        break;
    case 2:
        b = m1_save3E3934->state122D30[m2_slot3E398C] != 1;
        m = (-(uint32_t)b & 0xFFFFFFF1) + 0x14;       /* 1 -> 0x14, else 5 */
        break;
    case 3:
        m = (m1_save3E3934->state122D30[m2_slot3E3960] == 2) + 6;
        break;
    case 4:
        m2_cursor3E3998 = 1;
        m = 8;
        break;
    case 5:
        m = 10;
        break;
    case 6:
        b = m2_device3E393C != 2;
        m = ((b - 1) & 0xFFFFFFEE) + 0x15;            /* 2 -> 3, else 0x15 */
        break;
    case 8:
        r = (int)(sub_001A9750() >> 14);
        m = (r == 2 ? 0 : r == 1 ? 1 : 2) + 0x19;
        if (m == -1)
            return ret;
        break;
    case 9:
        m = 9;
        break;
    default:
        return ret;
    }
    if (m != m2_msg3E3974) {
        r1e_MsgShow(0, m);
        m2_msg3E3974 = m;
        m2_g3E3988 = 0;
        m2_msgFlag3E3964 = 1;
        m1_save3E3934->dirty1204A0 = 1;
    }
    return ret;
}
