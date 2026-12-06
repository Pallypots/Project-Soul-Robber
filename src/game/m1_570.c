/* Area m1, file 570: show/hide a model chain and set its tint (0x0011FCC0). Names inferred. */
#include <stdint.h>

typedef struct M1Col570 { float v[4]; } M1Col570;
typedef struct M1Tint570 { uint8_t unk00[0xD0]; M1Col570 colD0; int32_t modeE0; int32_t unkE4; } M1Tint570;
typedef struct M1Mdl570 { uint8_t unk00[0x20]; M1Tint570 *tint20; uint8_t unk24[0x6C]; M1Col570 col90; } M1Mdl570;
typedef struct M1Obj570 { uint8_t unk00[0x3C]; M1Mdl570 *mdl3C; } M1Obj570;

void m1_ChainShow1130F0(M1Obj570 *n, void *h, int on);
void sub_000F5D40(M1Col570 *d, const M1Col570 *s);     /* vec4 copy */
void sub_000F5D40c(M1Col570 *d, const M1Col570 *s);    /* same function; alias stops cl merging the branch copies */

/* 0x0011FCC0 (regargs o=ECX h=EAX mode=EDI): show/hide the chain, then give
   the model and its tint block a bright (mode 1) or dark colour, and set
   the tint mode to 0x44. */
void m1_ChainTint11FCC0(M1Obj570 *o, void *h, int mode)
{
    M1Col570 dark, bright;
    M1Mdl570 *m;
    M1Tint570 *t;

    dark.v[0] = 48.0f; dark.v[1] = 48.0f; dark.v[2] = 48.0f; dark.v[3] = 127.0f;
    bright.v[0] = 120.0f; bright.v[1] = 120.0f; bright.v[2] = 120.0f; bright.v[3] = 110.0f;
    m1_ChainShow1130F0(o, h, mode);
    m = o->mdl3C;
    t = m->tint20;
    if (mode == 1) {
        sub_000F5D40c(&m->col90, &bright);
        sub_000F5D40(&t->colD0, &bright);
    } else {
        sub_000F5D40(&m->col90, &dark);
        sub_000F5D40(&t->colD0, &dark);
    }
    t->modeE0 = 0x44;
    t->unkE4 = 0;
}
