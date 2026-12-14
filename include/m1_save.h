#ifndef M1_SAVE_H
#define M1_SAVE_H
/* Save data (pointer at 0x003E3934) for area m1. Names inferred; older files (m1_164.c
   M1Sv164, m1_184.c byte offsets) still carry their own views, to merge in cleanup. */
#include <stdint.h>

/* One save slot's summary (0x80 bytes). Hypothesis: five of them end where slotState begins. */
typedef struct M1SaveSlot {
    uint8_t  unk00[0x10];
    int32_t  kind10;            /* +0x10  1 = shown with the two-part header */
    int32_t  chapter14;         /* +0x14  chapter picture index */
    uint32_t playTime18;        /* +0x18  play time in seconds */
    int32_t  rooms;             /* +0x1C  rooms recorded in the slot */
    int32_t  msg20;             /* +0x20  message id for the status line */
    int32_t  label24;           /* +0x24  location label id */
    int32_t  clear28;           /* +0x28  nonzero once cleared */
    uint8_t  unk2C[0x80 - 0x2C];
} M1SaveSlot;

/* A message layer object (texture/sprite) hung off a message slot. */
typedef struct M1MsgObj {
    uint8_t  unk00[4];
    int16_t  w, h;              /* +0x04 */
    uint8_t  unk08[8];
    float    sx, sy;            /* +0x10 */
} M1MsgObj;

/* One on-screen message slot (0x20 bytes): layer at +0, its object at +8. */
typedef struct M1SaveMsg {
    uint8_t   layer[8];
    M1MsgObj *obj;              /* +0x08 */
    uint8_t   unk0C[0x14];
} M1SaveMsg;

typedef struct M1SaveData {
    uint8_t  roomBuf[2][0x10480];   /* +0x000000  double-buffered room image (0x3E399C picks) */
    uint8_t  unk020900[0x1204A0 - 0x20900];
    int32_t  sel;               /* +0x1204A0  yes/no answer */
    uint8_t  unk1204A4[0x122A20 - 0x1204A4];
    M1SaveMsg msg[4];           /* +0x122A20 */
    uint8_t  unk122AA0[0x10];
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
