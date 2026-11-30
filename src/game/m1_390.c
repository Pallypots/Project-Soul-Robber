/* Area m1, file 390: save sequence step. Names inferred. */
#include "m1_save.h"

extern int32_t m1_roomCur413164;
int  sub_000543C0(int n);                         /* regargs: n=ECX */
void sub_000720A0(float *t, int k);               /* count a timer down */
void sub_001A9C30(int slot);
int  sub_001A9CE0(int slot);
void m1_StampTime54CC0(void);

/* 0x56800: one step of the save sequence. Step 0 stamps the play time and waits 3 seconds
   (180 frames); step 1 prepares the chosen slot (formatting it first if needed) and returns 2
   when it is ready; step 2 writes up to 24 rooms and returns 1 when done. Returns 0 while
   still working. */
int m1_SaveStep056800(void) {
    int n;
    switch (m1_saveStep3E3930) {
    case 2:
        n = m1_roomCur413164;
        if (n > 0x18)
            n = 0x18;
        if (!sub_000543C0(n))
            return 0;
        m1_saveStep3E3930 = 0;
        return 1;
    case 1:
        sub_000720A0(&m1_saveTimer3E3978, 0);
        if (0.0f >= m1_saveTimer3E3978) {
            if (m1_save3E3934->slotState[m1_saveSlot3E3960] == 1)
                sub_001A9C30(m1_saveSlot3E3960);
            if (sub_001A9CE0(m1_saveSlot3E3960)) {
                m1_saveStep3E3930 = 0;
                return 2;
            }
            break;
        }
        return 0;
    case 0:
        m1_StampTime54CC0();
        m1_saveTimer3E3978 = 180.0f;
        break;
    default:
        return 0;
    }
    m1_saveStep3E3930++;
    return 0;
}

int              sub_00054C00(void);              /* nonzero: a save already exists */
unsigned __int64 sub_001A9750(void);              /* free bytes on the memory unit */
int              sub_00054860(void);              /* pick the slot to load */

/* 0x568C0: one step of the load sequence. Step 0 waits 12 frames; step 1 returns 2 when
   there is no save and too little free space (under 48 KB), else picks the slot; step 2
   reads the slot's rooms and returns 1 when done. Returns 0 while still working. */
int m1_LoadStep0568C0(void) {
    switch (m1_saveStep3E3930) {
    case 2:
        if (!sub_000543C0(m1_save3E3934->slots[m1_saveSlot3E3960].rooms))
            return 0;
        m1_saveStep3E3930 = 0;
        return 1;
    case 1:
        sub_000720A0(&m1_saveTimer3E3978, 0);
        if (0.0f >= m1_saveTimer3E3978) {
            if (!sub_00054C00() && sub_001A9750() < 0xC000) {
                m1_saveStep3E3930 = 0;
                return 2;
            }
            m1_saveSlot3E3960 = sub_00054860();
            m1_saveStep3E3930++;
        }
        return 0;
    case 0:
        m1_saveTimer3E3978 = 12.0f;
        m1_saveStep3E3930 = 1;
        return 0;
    default:
        return 0;
    }
}

/* 0x56980: one step of the continue-from-save sequence. Like 0x568C0, but step 1 returns 2
   when there is no save, 3 when reading the memory unit failed, else picks the slot. */
int m1_ContinueStep056980(void) {
    int r;
    switch (m1_saveStep3E3930) {
    case 2:
        if (!sub_000543C0(m1_save3E3934->slots[m1_saveSlot3E3960].rooms))
            return 0;
        m1_saveStep3E3930 = 0;
        return 1;
    case 1:
        sub_000720A0(&m1_saveTimer3E3978, 0);
        if (0.0f >= m1_saveTimer3E3978) {
            r = sub_00054C00();
            if (r == 0) {
                m1_saveStep3E3930 = 0;
                return 2;
            }
            if (r <= 0) {
                m1_saveStep3E3930 = 0;
                return 3;
            }
            m1_saveSlot3E3960 = sub_00054860();
            m1_saveStep3E3930++;
        }
        return 0;
    case 0:
        m1_saveTimer3E3978 = 12.0f;
        m1_saveStep3E3930 = 1;
        return 0;
    default:
        return 0;
    }
}
