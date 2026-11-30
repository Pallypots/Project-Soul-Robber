/* Area m1, file gs11 (built with /GS): room image read. Names inferred. */
#include "m1_save.h"

extern const char m1_roomFmt26752C[];   /* mission room file name format (room number) */
extern const char m1_roomFmt26C1D4[];   /* same folder, name from 0x52A10 */
int  sub_0007E0A0(char *buf, const char *fmt, ...);   /* sprintf */
int  sub_00052A10(void);
void sub_00053E20(const char *path, void *dst);       /* start a file read */
int  sub_00053C90(void);                              /* nonzero while the read is busy */
void sub_001B9720(void);
void sub_001B9FC0(int h);
int  sub_00084C00(void *image, int k);

/* 0x543C0: read room n (1..24; other values use the default room name) into the next room
   buffer, then when the read finishes swap the loaded room for it. Returns 1 when done.
   Input n in ECX; written as an ordinary parameter. */
int m1_RoomRead0543C0(int n) {
    char path[64];
    volatile int vn;   /* volatile copy: our cl would fold the signed range tests into one unsigned test */
    switch (m1_roomStep3E394C) {
    case 1:
        if (sub_00053C90())
            return 0;
        sub_001B9720();
        if (m1_roomHandle3E392C != -1) {
            sub_001B9FC0(m1_roomHandle3E392C);
            m1_roomHandle3E392C = -1;
        }
        m1_roomHandle3E392C = sub_00084C00(m1_save3E3934->roomBuf[m1_roomBuf3E399C], 0);
        m1_roomStep3E394C = 0;
        m1_roomReady3E39A4 = 0x80;
        m1_roomSlot3E398C = m1_saveSlot3E3960;
        return 1;
    case 0:
        m1_roomBuf3E399C = 1 - m1_roomBuf3E399C;
        vn = n;
        if (vn >= 0 && vn <= 0x18 && vn != 0)
            sub_0007E0A0(path, m1_roomFmt26752C, vn);
        else
            sub_0007E0A0(path, m1_roomFmt26C1D4, sub_00052A10());
        sub_00053E20(path, m1_save3E3934->roomBuf[m1_roomBuf3E399C]);
        m1_roomStep3E394C++;
        return 0;
    default:
        return 0;
    }
}
