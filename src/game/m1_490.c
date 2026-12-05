/* Area m1, file 490: title "continue / save" menu step (0x00056E10). Names inferred. */
#include <stdint.h>
#include "m1_save.h"

extern int32_t   m1_menuState3E3958;     /* 0x003E3958 menu step */
extern int32_t   m1_menuNo3E395C;        /* 0x003E395C cursor: 0 first entry, 1 second */
extern int32_t   m1_menuMode3E3990;      /* 0x003E3990 1 = continuing a save */
extern int32_t   m1_menuHint3E3998;      /* 0x003E3998 button hint, -1 none */
extern int32_t   m1_menuMsg3E3974;       /* 0x003E3974 message shown */
extern int32_t   m1_loadOk3E3910;        /* 0x003E3910 */
extern uint32_t *m1_padMasks2C4AE8;      /* 0x002C4AE8 [0] accept, [1] cancel */
extern int32_t   m1_ynDone3E3988;        /* 0x003E3988 */
extern int32_t   m1_ynSel3E3964;         /* 0x003E3964 */
int  a30_RecFlags(int i);
int  a30_RecF0C(int i);
int  a30_RecF10(int i);
int  a30_RecF1C(int i);
int  a30_RecF20(int i);
int  a30_RecF24(int i);
void a4c_SoundStartDefault(int i);
int  m1_ContinueStep056980(void);
int  r1h_SlotSelect(void);
int  m1_YesNo054D50(void);
void a60_StepByFrame(float *v, int dir);
int  r4d_SaveCheck(int slot);
void r1e_MsgShow(int i, int id);         /* regargs: i=EAX */

/* 0x00056E10: one frame of the menu: read the pad, advance the step (toggle the
   cursor, continue, pick a slot, confirm, check the save), then show the step's
   message if it changed. Returns 1 when the menu is done. */
int m1_SaveMenuStep056E10(void)
{
    int ret = 0;
    int msg = -1;
    uint32_t press, held;

    a30_RecFlags(0);
    press = a30_RecF0C(0);
    held = a30_RecF10(0);
    a30_RecF1C(0);
    press |= a30_RecF20(0);
    held |= a30_RecF24(0);
    m1_menuHint3E3998 = -1;
    switch (m1_menuState3E3958) {
    case 0:
        m1_menuMode3E3990 = 0;
        if (held & 0xA000) {
            m1_menuNo3E395C = 1 - m1_menuNo3E395C;
            a4c_SoundStartDefault(0);
        } else if (m1_padMasks2C4AE8[0] & press) {
            if (!m1_menuNo3E395C) {
                m1_saveTimer3E3978 = 12.0f;
                m1_menuState3E3958 = 1;
                a4c_SoundStartDefault(1);
            } else {
                ret = 1;
                a4c_SoundStartDefault(1);
            }
        } else if (m1_padMasks2C4AE8[1] & press) {
            a4c_SoundStartDefault(2);
            ret = 1;
        }
        break;
    case 1:
        switch (m1_ContinueStep056980()) {
        case 1:
            m1_menuMode3E3990 = 1;
            m1_menuState3E3958 = 2;
            break;
        case 2:
            m1_menuState3E3958 = 7;
            break;
        case 3:
            m1_menuState3E3958 = 8;
            break;
        }
        break;
    case 2:
        switch (r1h_SlotSelect()) {
        case 1:
            m1_menuState3E3958 = 3;
            break;
        case 2:
            m1_menuState3E3958 = 0;
            break;
        }
        break;
    case 3: {
        int r = m1_YesNo054D50();
        if (r == 1) {
            m1_saveTimer3E3978 = 180.0f;
            m1_menuState3E3958 = 4;
        } else if (r == 2) {
            m1_menuState3E3958 = r;
        }
        break;
    }
    case 4:
        a60_StepByFrame(&m1_saveTimer3E3978, 0);
        if (0.0f >= m1_saveTimer3E3978) {
            switch (r4d_SaveCheck(m1_saveSlot3E3960)) {
            case 0:
                m1_menuState3E3958 = 5;
                break;
            case 1:
                m1_menuState3E3958 = 10;
                break;
            case 2:
                m1_menuState3E3958 = 9;
                break;
            }
        }
        break;
    case 5:
        msg = 0x10;
        if (m1_padMasks2C4AE8[0] & press) {
            ret = 1;
            m1_loadOk3E3910 = 1;
        }
        break;
    case 6:
        break;
    case 7:
    case 8:
    case 9:
    case 10:
        if (m1_padMasks2C4AE8[0] & press)
            m1_menuState3E3958 = 0;
        break;
    }
    m1_menuHint3E3998 = -1;
    switch (m1_menuState3E3958) {
    case 0:
        msg = 0;
        break;
    case 1:
        msg = 1;
        m1_menuHint3E3998 = 0;
        break;
    case 2:
        msg = (m1_save3E3934->slotState[m1_roomSlot3E398C] == 1) ? 0x14 : 0xC;
        break;
    case 3:
        msg = 0xD;
        break;
    case 4:
        msg = 0xE;
        m1_menuHint3E3998 = 2;
        break;
    case 5:
        msg = 0x10;
        break;
    case 7:
        msg = 0xB;
        break;
    case 8:
    case 10:
        msg = 4;
        break;
    case 9:
        msg = 0xF;
        break;
    default:
        if (msg == -1)
            return ret;
        break;
    }
    if (msg != m1_menuMsg3E3974) {
        r1e_MsgShow(0, msg);
        m1_menuMsg3E3974 = msg;
        m1_ynDone3E3988 = 0;
        m1_ynSel3E3964 = 1;
        m1_save3E3934->sel = 1;
    }
    return ret;
}
