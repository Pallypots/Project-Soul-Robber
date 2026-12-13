/* Area m1, file 605: link-5 stepper countdown. Names inferred. */
#include <stdint.h>

typedef struct M1St605 {
    uint8_t unk00[0x80];
    int32_t st80;               /* +0x80 what to do when the timer runs out */
    uint8_t unk84[4];
    float   t88;                /* +0x88 countdown */
    uint8_t unk8C[0xD4 - 0x8C];
    float   fD4;                /* +0xD4 */
    uint8_t unkD8[0xE8 - 0xD8];
    float   rot[4];             /* +0xE8 reset to (0, 0, 0, 1) */
} M1St605;
extern float m1_frameRate42C85C;
M1St605 *sub_0001D960(void *o, int link);
int  sub_001C7EE1(void);                       /* rand */
void sub_000F3B00(void *o, int v);
void sub_000F3B30(void *o, int v);
void sub_000F3B70(void *o, int v);
void sub_000F3BB0(void *o, int a, int b);

/* 0x00108BB0: count the object's link-5 stepper timer down by the frame
   rate; when it runs out act by st80 (3: set 0x20/0x44 and reset the
   rotation; 2: set 0xC, reset the rotation and 0xF3B70(3); 1: pick a random
   -9..-18 value for +0xD4) and clear the timer. The object comes in EDI
   (written as an ordinary parameter); a null object hangs. */
void m1_StepTimer108BB0(void *o)
{
    M1St605 *s;
    if (o == 0) for (;;) ;
    s = sub_0001D960(o, 5);
    s->t88 -= m1_frameRate42C85C;
    if (!(0.0f >= s->t88))
        return;
    switch (s->st80) {
    case 3:
        sub_000F3B00(o, 0x20);
        sub_000F3B30(o, 0x44);
        sub_000F3BB0(o, 0, 0);
        s->rot[0] = 0.0f;
        s->rot[1] = 0.0f;
        s->rot[2] = 0.0f;
        s->rot[3] = 1.0f;
        s->t88 = 0.0f;
        return;
    case 2:
        sub_000F3B30(o, 0xC);
        sub_000F3BB0(o, 0, 0);
        s->rot[0] = 0.0f;
        s->rot[1] = 0.0f;
        s->rot[2] = 0.0f;
        s->rot[3] = 1.0f;
        sub_000F3B70(o, 3);
        s->t88 = 0.0f;
        return;
    case 1:
        sub_000F3BB0(o, 0, 0);
        s->fD4 = ((float)sub_001C7EE1() * (1.0f / 32767.0f) + 1.0f) * -9.0f;
        break;
    }
    s->t88 = 0.0f;
}
