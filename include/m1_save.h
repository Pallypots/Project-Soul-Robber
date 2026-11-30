#ifndef M1_SAVE_H
#define M1_SAVE_H
/* Save data (pointer at 0x003E3934) for area m1. Names inferred; older files (m1_164.c
   M1Sv164, m1_184.c byte offsets) still carry their own views, to merge in cleanup. */
#include <stdint.h>

/* One save slot's summary (0x80 bytes). Hypothesis: five of them end where slotState begins. */
typedef struct M1SaveSlot {
    uint8_t  unk00[0x1C];
    int32_t  rooms;             /* +0x1C  rooms recorded in the slot */
    uint8_t  unk20[0x80 - 0x20];
} M1SaveSlot;

typedef struct M1SaveData {
    uint8_t  roomBuf[2][0x10480];   /* +0x000000  double-buffered room image (0x3E399C picks) */
    uint8_t  unk020900[0x1204A0 - 0x20900];
    int32_t  sel;               /* +0x1204A0  yes/no answer */
    uint8_t  unk1204A4[0x122AB0 - 0x1204A4];
    M1SaveSlot slots[5];        /* +0x122AB0 */
    int32_t  slotState[5];      /* +0x122D30  1 = slot needs formatting (inferred) */
} M1SaveData;

extern M1SaveData *m1_save3E3934;
extern int32_t     m1_saveStep3E3930;
extern int32_t     m1_saveSlot3E3960;
extern float       m1_saveTimer3E3978;
extern int32_t     m1_roomStep3E394C;       /* room read sub-step */
extern int32_t     m1_roomHandle3E392C;     /* loaded room handle, -1 = none */
extern int32_t     m1_roomBuf3E399C;        /* which roomBuf is current (0/1) */
extern uint8_t     m1_roomReady3E39A4;
extern int32_t     m1_roomSlot3E398C;

#endif
