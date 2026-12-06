/* Area m1, file 517: stage unload state machine. Names inferred. */
#include <stdint.h>

extern int32_t  m1_unloadStep3F075C;    /* 0x003F075C */
extern int32_t  m1_unloadFlag3F0A78;    /* 0x003F0A78 */
extern int32_t  m1_unloadStream3F0A54;  /* 0x003F0A54 */
extern int32_t  m1_stage3F0758;         /* 0x003F0758 (start of the stage record) */
extern int32_t  m1_stageFlag3F0760;     /* 0x003F0760 */
extern int32_t  m1_scene3F1B18;         /* 0x003F1B18 */
extern uint8_t  m1_snd3E1270[];         /* 0x003E1270 */
extern uint8_t  m1_stats41FEC0[];       /* 0x0041FEC0 */

void sub_0019B9E0(void);
int  sub_000EE240(void);
int  sub_000EC630(void);
void sub_0019AA00(int s, int a);
void sub_0019A9B0(int s);
int  sub_0019A930(int s);
int  sub_0019A900(int i);
void sub_001AA7C0(void);
void sub_00019000(void *l, int a);
void sub_000BCA50(int a);
void m1_StopVoicesA8B80(void);
void m1_CloseScreenE7580(void);
void sub_000ED600(int k);
void sub_000ED560(int k);
void sub_000ED4F0(int k);
void sub_00196AE0(void);
void sub_001895A0(void);
void sub_0017EF30(void);
void sub_000EC770(void);
void sub_000ECB60(void);
void sub_000ECBB0(void);
void sub_00048270(void);
void sub_000E1270(int32_t *stage);
void m1_FreeRigE1E90(int32_t *stage);
void sub_0004F5D0(int id);
void sub_000D0200(void *pl, int a, int b);
void Player_D0450(void);
void sub_000D2A50(void *pl, int mode);
void Player_Refresh(void);
void sub_000CFF90(void *pl, int a, int b);
void sub_00025D50(int a, int b);
void sub_00038FA0(void);
void sub_00038070(int s);
void rtc_SetScale(float k);
void sub_0019BEB0(int size);
void sub_0019B9F0(void);

/* release object group k (three passes) */
#define M1_RELEASE517(k) (sub_000ED600(k), sub_000ED560(k), sub_000ED4F0(k))

/* 0xE3050: one step of unloading the stage; 0 while busy, 1 when done (step -1).
   Steps: start, wait for 0xEE240, wait for 0xEC630, stop the stream, wait for it,
   wait for the three channels to go quiet, then release the stage's object groups
   (by stage kind), free its records and reset the player and scene. No inputs. */
int m1_StageUnloadE3050(void)
{
    int i;
    switch (m1_unloadStep3F075C) {
    case 0:
        sub_0019B9E0();
        m1_unloadFlag3F0A78 = 0;
        m1_unloadStep3F075C = 1;
    case 1:
        if (sub_000EE240() == 1) m1_unloadStep3F075C = 2;
        return 0;
    case 2:
        if (sub_000EC630() == 1) m1_unloadStep3F075C = 3;
        return 0;
    case 3:
        sub_0019AA00(m1_unloadStream3F0A54, 0);
        sub_0019A9B0(m1_unloadStream3F0A54);
        m1_unloadStep3F075C = 4;
        return 0;
    case 4:
        if (!sub_0019A930(m1_unloadStream3F0A54)) {
            m1_unloadStream3F0A54 = -1;
            m1_unloadStep3F075C = 5;
        }
        return 0;
    case 5:
        for (i = 0; i < 3; i++)
            if (sub_0019A900(i) > 0) break;
        if (i == 3) {
            sub_001AA7C0();
            m1_unloadStep3F075C = 6;
        }
        return 0;
    case 6:
        sub_00019000(m1_snd3E1270, 1);
        sub_000BCA50(0);
        m1_StopVoicesA8B80();
        m1_CloseScreenE7580();
        switch (m1_stage3F0758) {
        case 0:
            M1_RELEASE517(5);
            M1_RELEASE517(4);
            M1_RELEASE517(2);
            M1_RELEASE517(3);
            sub_00196AE0();
            sub_001895A0();
            break;
        case 4:
            M1_RELEASE517(4);
            M1_RELEASE517(3);
            sub_0017EF30();
            break;
        case 1: case 2: case 3: case 5:
            M1_RELEASE517(5);
            M1_RELEASE517(4);
            M1_RELEASE517(3);
            break;
        case 6:
            M1_RELEASE517(3);
            sub_000EC770();
            sub_000ECB60();
            sub_000ECBB0();
            break;
        }
        sub_00048270();
        sub_000E1270(&m1_stage3F0758);
        m1_FreeRigE1E90(&m1_stage3F0758);
        if (m1_stageFlag3F0760) sub_0004F5D0(0xD9);
        sub_000D0200(m1_stats41FEC0, 0, 0);
        Player_D0450();
        sub_000D2A50(m1_stats41FEC0, 0);
        Player_Refresh();
        sub_000CFF90(m1_stats41FEC0, 0, 0);
        sub_00025D50(2, 0);
        sub_00038FA0();
        sub_00038070(m1_scene3F1B18);
        rtc_SetScale(1.0f);
        sub_0019BEB0(0x2000);
        sub_0019B9F0();
        m1_unloadStep3F075C = -1;
    }
    return 1;
}
