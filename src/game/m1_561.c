/* Area m1, file 561: voice parameter setup (0x000A8510). Names inferred. */
#include <stdint.h>
#include <xmmintrin.h>

/* View of M1Voice (include/m1_voice.h) with the fields this function touches. */
typedef struct M1Voice561 {
    uint32_t flags;              /* +0x00 */
    uint8_t  unk04[0x18];
    int32_t  mode1C;             /* +0x1C */
    uint8_t  unk20[0x24];
    float    f44;                /* +0x44 */
    uint8_t  unk48[0x48];
    float    spin90;             /* +0x90 */
} M1Voice561;

typedef struct M1VoiceParm { int32_t mode, flags, spin; } M1VoiceParm;

int aab_Rand(void);

/* 0x000A8510 (regargs v=EDI param=EDX): apply entry param of a 16-row table:
   set the voice mode, add flag bits in mode 4, lower +0x44 by 20 in mode 5,
   and give rows with the spin bit a random +/-0.0314 spin. */
void sub_000A8510(M1Voice561 *v, int param)
{
    M1VoiceParm t[16] = {
        { 4, 0, 0 }, { 4, 0, 1 }, { 4, 0x300, 0 }, { 4, 0x300, 1 },
        { 4, 0x100, 0 }, { 4, 0x100, 1 }, { 5, 0, 0 }, { 5, 0, 1 },
        { 6, 0, 0 }, { 6, 0, 1 }, { 4, 0, 0 }, { 4, 0, 0 },
        { 4, 0, 0 }, { 4, 0, 0 }, { 4, 0, 0 }, { 4, 0, 0 },
    };
    M1VoiceParm *e = (M1VoiceParm *)((char *)t + param * (int)sizeof(M1VoiceParm));

    v->mode1C = e->mode;
    if (e->mode == 4)
        v->flags |= e->flags;
    else if (e->mode == 5)
        _mm_store_ss(&v->f44, _mm_sub_ss(_mm_load_ss(&v->f44), _mm_set_ss(20.0f)));
    if (e->spin)
        v->spin90 = (aab_Rand() & 1) ? -0.031415928f : 0.031415928f;
}
