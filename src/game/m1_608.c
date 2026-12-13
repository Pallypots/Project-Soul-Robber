/* Area m1, file 608: drop pickups for a defeated object (0x000A95E0). Names inferred. */
#include <stdint.h>

typedef struct M1Obj608 {
    uint8_t  unk00[4];
    int32_t  type04;
    int32_t  id08;
    uint8_t  unk0C[4];
    uint32_t flags10;
    uint8_t  unk14[0x60 - 0x14];
    float    pos60[4];
} M1Obj608;

extern uint32_t m1_gameMode41FF94;                    /* 0x0041FF94 */
extern int32_t  m1_worldA41316C;                      /* 0x0041316C */
extern int32_t  m1_worldB413170;                      /* 0x00413170 */
int32_t sub_000A82C0(M1Obj608 *o);                    /* pickup count */
void    sub_000A8ED0(int32_t n, void *pos, void *v, int32_t z);
void    sub_000A8D10(M1Obj608 *o);
void    sub_000A9140(int a, int b, const float *pos, const float *dir);

/* 0x000A95E0: in game modes 0-1, if the object is marked (flag 8) spawn its
   pickups (type 0xC only for ids 0xF4/0xF6/0xF8; never type 4 id 7) and
   run 0x000A8D10; in later modes run 0x000A8D10 for type 3 (not ids
   1/6/0xB, id 2 only when marked) and start effect a near it unless the
   world is 9 with no B. The volatile id keeps the equality chains (cl
   would turn them into a bit test). */
void m1_DropPickups0A95E0(M1Obj608 *o, void *v, int a)
{
    volatile int32_t id;
    if (m1_gameMode41FF94 <= 1) {
        if (!(o->flags10 & 8))
            return;
        if (o->type04 == 0xC) {
            id = o->id08;
            if (id == 0xF4 || id == 0xF6 || id == 0xF8)
                sub_000A8ED0(sub_000A82C0(o), o->pos60, v, 0);
            sub_000A8D10(o);
            return;
        }
        if (o->type04 == 4 && o->id08 == 7)
            return;
        sub_000A8ED0(sub_000A82C0(o), o->pos60, v, 0);
        sub_000A8D10(o);
        return;
    }
    if (o->type04 == 3) {
        id = o->id08;
        if (id == 1 || id == 6 || id == 0xB)
            return;
        if (id != 2 || (o->flags10 & 8))
            sub_000A8D10(o);
    }
    if (m1_worldA41316C == 9 && m1_worldB413170 == 0)
        return;
    sub_000A9140(a, 0, o->pos60, v);
}
