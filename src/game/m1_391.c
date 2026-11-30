/* Area m1, file 391: light set from an object's light records. Names inferred. */
#include "m1_light.h"

const M1Vec4 *r6b_ObjRecA(void *obj, int k);       /* 0x7AA70: light colour */
const M1Vec4 *r6b_ObjRecB(void *obj, int k);       /* 0x7AA90: light direction */
const M1Vec4 *r6b_Obj144(int k);                   /* 0x7AA60: ambient */
int sub_0003D6F0(int a, int b, M1LightSet *set);   /* regargs: a=EAX b=ECX set=EDX */

/* 0x3D7B0: fill a light set: header '@LGT' '0100', and all four lights set to object obj's
   colour and direction with ambient k; then register it (0x3D6F0). */
int sub_0003D7B0(M1LightSet *set, void *obj, int k) {
    const M1Vec4 *col, *dir, *amb;
    M1LightEntry *volatile l;   /* volatile walk pointer keeps base+offset addressing (our cl bumps it first) */
    set->magic = 0x54474C40;
    set->version = 0x30303130;
    set->f0C = 0;
    set->pointCount = 0;
    col = r6b_ObjRecA(obj, 0);
    dir = r6b_ObjRecB(obj, 0);
    amb = r6b_Obj144(k);
    l = set->light;
    while (l != set->light + 4) {
        l->dir = *dir;
        l->colour = *col;
        l->ambient = *amb;
        l++;
    }
    return sub_0003D6F0(0, 0, set);
}
