/* Area b13, file 4: enemy taunt voice picker (0x00135550). Names inferred. */
#include <stdint.h>

typedef struct B13vExt {
    uint8_t  unk000[8];
    uint32_t flags08;           /* 0x2000/0x4000/0x8000 player came near (3 ranges),
                                   0x10000/0x20000/0x40000 their line was said,
                                   0x400/0x800 requested lines, 0x100000 ready */
    uint8_t  unk00C[0x178 - 0x0C];
    float    wait178;           /* time until the next idle line */
    uint8_t  unk17C[0x184 - 0x17C];
    int32_t  voice184;          /* playing voice, -1 none */
} B13vExt;
typedef struct B13vObj { uint8_t unk000[0x278]; B13vExt *ext278; } B13vObj;
typedef struct B13vPlayer { uint8_t unk00[0x64]; float z64; } B13vPlayer;

extern B13vPlayer *g_playerObj;

int sub_001C7EE1(void);                     /* rand */
int sub_00048B20(int id, int a);            /* play voice */

/* 0x00135550: remembers how close the player has come (z <= -150, -240,
   -330) and, while no voice is playing, picks the next line: the first
   time for each range, a requested line (0x400 random of two, 0x800), or
   an idle line (random of two) once the wait has run out; plays it and
   waits 5 again. */
void b13_TauntVoice135550(void *self, B13vObj *o)
{
    B13vExt *e = o->ext278;
    volatile uint32_t f;        /* volatile: cl would merge each pair of flag tests */
    float z;
    int id;
    volatile uint8_t b;         /* keeps the original's neg/sbb selects */

    if (!(e->flags08 & 0x100000) && e->voice184 == -1)
        e->flags08 |= 0x100000;
    z = g_playerObj->z64;
    if (-150.0f >= z && !(e->flags08 & 0x2000))
        e->flags08 |= 0x2000;
    else if (-240.0f >= z && !(e->flags08 & 0x4000))
        e->flags08 |= 0x4000;
    else if (-330.0f >= z && !((int16_t)e->flags08 < 0))
        e->flags08 |= 0x8000;
    if (e->voice184 != -1)
        return;
    f = e->flags08;
    if ((f & 0x2000) && !(f & 0x10000)) {
        e->flags08 = f | 0x10000;
        id = 0x20B;
    } else if ((f & 0x4000) && !(f & 0x20000)) {
        e->flags08 = f | 0x20000;
        id = 0x210;
    } else if ((int16_t)f < 0 && !(f & 0x40000)) {
        e->flags08 = f | 0x40000;
        id = 0x20D;
    } else if (f & 0x400) {
        e->flags08 = f & ~0x400;
        b = (uint8_t)sub_001C7EE1() & 1;
        id = (-(int)b & 0xFFFFFFFE) + 0x20C;      /* 0x20A or 0x20C */
    } else if (f & 0x800) {
        e->flags08 = f & ~0x800;
        id = 0x20F;
    } else if (0.0f >= e->wait178) {
        b = (uint8_t)sub_001C7EE1() & 1;
        id = (-(int)b & 0xFFFFFFFD) + 0x211;      /* 0x20E or 0x211 */
    } else {
        return;
    }
    e->wait178 = 5.0f;
    e->voice184 = sub_00048B20(id, 0);
}
