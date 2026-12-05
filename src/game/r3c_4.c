/* Area r3c, file 4: approach step at 0x00173FE0. Names inferred. */
#include "r3c.h"

extern R3cObj *r3c_player420E98;
int sub_00172EE0(const float *pos, R3cObj *o, int range);   /* pos=EAX o=ESI range=stack */
int sub_000833E0(void *anim);

/* 0x00173FE0: state 0 waits until the player is within act->i54 (then plays clip 7 for type-9 objects with
   flag 0x1000, else clip 0, and advances); state 2 waits for the animation to finish; other states wait for
   0x1730A0 (k 2.0) and play clip 0. States 2 and higher go back to 1. */
void r3c_Approach173FE0(R3cObj *obj, R3cObj *act)
{
    switch (act->state50) {
    case 0:
        if (!sub_00172EE0(r3c_player420E98->pos60, obj, act->i54))
            return;
        if (obj->i08 == 9 && (act->flags5C & 0x1000)) {
            sub_00172C90(obj, act, 7);
            act->state50++;
            return;
        }
        sub_00172C90(obj, act, 0);
        act->state50++;
        return;
    case 1:
        return;
    case 2:
        if (sub_000833E0(obj->anim30))
            act->state50 = 1;
        return;
    default:
        if (sub_001730A0(obj, act, 2.0f)) {
            sub_00172C90(obj, act, 0);
            act->state50 = 1;
        }
        return;
    }
}
