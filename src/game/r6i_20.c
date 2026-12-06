/* Area r6i, file 20: status help text (0x00068D50). Names inferred. */
#include "r6i.h"

extern uint8_t  r6b_obj429050[];          /* 0x00429050 */
extern int32_t  r6d_g429708;              /* 0x00429708 */
extern uint8_t  r6d_iconRows429718[][20]; /* 0x00429718 */
extern int32_t  r6d_iconSlot26DC68[];     /* 0x0026DC68 */
void sub_001B9720(void);

/* 0x00068D50: per frame, refresh the status object; once the screen is fully
   shown (alpha 0x80, flag 1) put the help message for the current phase in
   text box 0: phase 0 the first icon, phase 1 the selected slot's icon
   (slots 12 and 13 message 3, slot 14 message 0x1D), phase 4 the first icon
   of the current row, anything else message 0. */
void r6i_StatusHelp(void)
{
    int id;
    sub_001B9720();
    sub_00015070(r6b_obj429050);
    if (r6i_alpha428F98 != 0x80 || r6g_b428F80[3] != 1)
        return;
    id = 0;
    switch (r6g_b428F80[1]) {
    case 0:
        id = r6d_icons42970C[0];
        break;
    case 1:
        if (r6d_g428F8C == 12 || r6d_g428F8C == 13)
            id = 3;
        else if (r6d_g428F8C == 14)
            id = 0x1D;
        else
            id = r6d_icons42970C[r6d_iconSlot26DC68[r6d_g428F8C]];
        break;
    case 4:
        id = r6d_iconRows429718[r6d_g429708][0];
        break;
    }
    r6d_StatusShowText(0, id);
}
