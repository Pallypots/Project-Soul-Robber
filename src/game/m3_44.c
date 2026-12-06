/* Area m3, file 44: effect pool spawn (0x000C7B70). Names inferred. */
#include <stdint.h>

typedef struct M3Body44 { uint8_t unk00[0xD0]; float colD0[4]; } M3Body44;
typedef struct M3Fx44 {
    uint8_t   unk00[4];
    int32_t   on4;            /* +0x04 */
    int32_t   mode8;          /* +0x08 */
    uint32_t  flagsC;         /* +0x0C */
    uint8_t   unk10[0x20 - 0x10];
    M3Body44 *body20;         /* +0x20 */
    uint8_t   unk24[0x60 - 0x24];
    float     pos60[4];       /* +0x60 */
    uint8_t   unk70[0x14C - 0x70];
    int32_t   set14C;         /* +0x14C */
} M3Fx44;                     /* 0x150 bytes */
typedef struct M3PC44 { int32_t f0; uint8_t unk04[0x14]; float v18[4]; uint8_t unk28[0x30]; M3Fx44 *p58; } M3PC44;
extern M3PC44  m3_fxPool41CD40[4];   /* 0x0041CD40 */
extern void   *m1_scene42C8E4;       /* 0x0042C8E4 */
extern M3Fx44 *m1_rbDData41E290;     /* 0x0041E290 four effect objects */
extern void   *m1_rbCData41CFFC;     /* 0x0041CFFC */
void sub_00022380(M3Fx44 *o, void *src, void *scene);
void sub_0001E9B0(void *scene, M3Fx44 *o, int32_t set, int32_t a, int32_t b);
void sub_000F5D40(void *dst, const void *src);
void sub_000D04E0(M3Fx44 *o, const float *col);
void sub_0001EBF0(M3Fx44 *o, int32_t z);

/* 0x000C7B70: for each pool record marked for spawning (sign bit) attach
   effect object i, start it at the record's position and colour it with the
   body colour whose alpha is 105/80/64/40 + 7 (not below 0). */
void m3_FxPoolSpawnC7B70(void)
{
    void *scene = m1_scene42C8E4;
    M3Fx44 *o = m1_rbDData41E290;
    uint8_t *q;
    struct { float col[4]; float a[4]; } c;
    float *ap = c.a;
    float t;

    for (q = (uint8_t *)&m3_fxPool41CD40[0].p58; (int32_t)q < (int32_t)(uint8_t *)&m3_fxPool41CD40[4].p58;
         q += sizeof(M3PC44), o++, ap++) {
        M3PC44 *e = (M3PC44 *)(q - 0x58);
        if (e->f0 < 0) {
            e->p58 = o;
            sub_00022380(o, m1_rbCData41CFFC, scene);
            sub_0001E9B0(scene, e->p58, e->p58->set14C, 5, 0x11);
            e->p58->flagsC |= 1;
            e->p58->on4 = 1;
            e->p58->mode8 = 3;
            sub_000F5D40(e->p58->pos60, e->v18);
            e->f0 |= 1;
            c.col[0] = 0.0f; c.col[1] = 0.0f; c.col[2] = 0.0f; c.col[3] = 0.0f;
            c.a[0] = 105.0f; c.a[1] = 80.0f; c.a[2] = 64.0f; c.a[3] = 40.0f;
            sub_000F5D40(c.col, e->p58->body20->colD0);
            t = *ap + 7.0f;
            c.col[3] = t;
            if (0.0f > t)
                c.col[3] = 0.0f;
            sub_000D04E0(e->p58, c.col);
            sub_0001EBF0(o, 0);
        }
    }
}
