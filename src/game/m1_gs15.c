/* Area m1, file gs15 (built with /GS): room image view step. Names inferred. */
#include "m1_save.h"

extern const char m1_roomFmt26752C[];   /* mission room file name format (room number) */
extern const char m1_roomFmt26C1D4[];   /* same folder, name from 0x52A10 */
extern float r1j_ioWait3E39A0;          /* 0x003E39A0 fade timer */
int  sub_0007E0A0(char *buf, const char *fmt, ...);   /* sprintf */
int  sub_00052A10(void);
void sub_00053E20(const char *path, void *dst);       /* start a file read */
int  sub_00053C90(void);                              /* nonzero while the read is busy */
void sub_001B9720(void);
void sub_001B9FC0(int h);
int  sub_00084C00(void *image, int k);
void sub_000720A0(float *t, int dir);                 /* step a timer by one frame */

/* 0x000544F0: show the room image of the current save slot: read it into
   the next room buffer (step 0), fade the old one out (1), swap the
   texture once the read finishes (2) and fade the new one in (3). Returns 1
   when the fade-in ends. */
int m1_RoomViewStep544F0(void)
{
    char path[64];
    int done = 0;
    volatile int vn;   /* volatile copy keeps the signed range tests */

    switch (m1_roomStep3E394C) {
    case 0:
        vn = m1_save3E3934->slots[m1_saveSlot3E3960].rooms;
        m1_roomBuf3E399C = 1 - m1_roomBuf3E399C;
        if (vn >= 0 && vn <= 0x18 && vn != 0)
            sub_0007E0A0(path, m1_roomFmt26752C, vn);
        else
            sub_0007E0A0(path, m1_roomFmt26C1D4, sub_00052A10());
        sub_00053E20(path, m1_save3E3934->roomBuf[m1_roomBuf3E399C]);
        r1j_ioWait3E39A0 = 10.0f;
        m1_roomStep3E394C++;
        goto opaque;
    case 1:
        sub_000720A0(&r1j_ioWait3E39A0, 0);
        m1_roomReady3E39A4 = (uint8_t)(int)(r1j_ioWait3E39A0 * 12.8f);
        if (r1j_ioWait3E39A0 <= 0.0f) {
            m1_roomStep3E394C++;
            m1_roomReady3E39A4 = 0;
            return done;
        }
        break;
    case 2:
        if (sub_00053C90())
            break;
        m1_roomSlot3E398C = m1_saveSlot3E3960;
        sub_001B9720();
        if (m1_roomHandle3E392C != -1) {
            sub_001B9FC0(m1_roomHandle3E392C);
            m1_roomHandle3E392C = -1;
        }
        m1_roomHandle3E392C = sub_00084C00(m1_save3E3934->roomBuf[m1_roomBuf3E399C], 0);
        m1_roomStep3E394C++;
        r1j_ioWait3E39A0 = 10.0f;
        return done;
    case 3:
        sub_000720A0(&r1j_ioWait3E39A0, 0);
        m1_roomReady3E39A4 = (uint8_t)(0x80 - (int)(r1j_ioWait3E39A0 * 12.8f));
        if (r1j_ioWait3E39A0 <= 0.0f) {
            done = 1;
            m1_roomStep3E394C = 0;
        opaque:
            m1_roomReady3E39A4 = 0x80;
        }
        break;
    }
    return done;
}
