/* Area r2, file 10: event-attribute floor pick. Names inferred. */
#include <stdint.h>
#include "r2.h"

/* One event-attribute quad: four corners and the event id. */
typedef struct R2EvQuad10 { float a[3]; float b[3]; float c[3]; float d[3]; int32_t id30; } R2EvQuad10;
typedef struct R2EvAtr10 { uint8_t unk00[4]; int32_t count04; } R2EvAtr10;
/* Hits found by 0x0D97B0 for 0x0D9100: count, quad index per hit, hit point per hit. */
typedef struct R2EvHits10 { int32_t count; int32_t id04[255]; float pt400[255][4]; } R2EvHits10;

extern R2EvAtr10  *r2_eventAtr3EDC24;      /* 0x003EDC24 */
extern R2EvQuad10 *r2_eventAtrBody3EDC2C;  /* 0x003EDC2C */

float r4_Distance(const float *a, const float *b);
void  sub_000F5D40(void *dst, const void *src);
int   sub_00080470(const float *a, const float *b, const float *c, const float *from,
                   const float *to, float *t, float *out);

/* 0x0D97B0: when pos has moved away from the block at 0x3EDC00, cast the segment from
   pos to the block's old position (both 2.5 lower) against every event quad (two
   triangles each), collect the hits and store the id of the quad nearest pos in the
   block's +0x10 (-1 when none). regargs: pos=ECX; calls 0x0D9100 with t=EBX. */
void r2_EventPick0D97B0(const float *pos)
{
    R2EvHits10 h;
    float from[4], to[4], out[4], t[4];
    float p0[4], p1[4], p2[4], p3[4];
    R2EvQuad10 *q;
    int n, i, r;
    r2_blk3EDC00.i10 = -1;
    if (r4_Distance(pos, &r2_blk3EDC00) <= 0.0001f || r2_eventAtr3EDC24 == 0) return;
    n = r2_eventAtr3EDC24->count04;
    sub_000F5D40(from, pos);
    from[1] -= 2.5f;
    sub_000F5D40(to, &r2_blk3EDC00);
    to[1] -= 2.5f;
    h.count = 0;
    for (i = 0, q = r2_eventAtrBody3EDC2C; i < n; i++, q++) {
        p0[0] = q->a[0]; p0[1] = q->a[1]; p0[2] = q->a[2]; p0[3] = 1.0f;
        p1[0] = q->b[0]; p1[1] = q->b[1]; p1[2] = q->b[2]; p1[3] = 1.0f;
        p2[0] = q->c[0]; p2[1] = q->c[1]; p2[2] = q->c[2]; p2[3] = 1.0f;
        p3[0] = q->d[0]; p3[1] = q->d[1]; p3[2] = q->d[2]; p3[3] = 1.0f;
        if (sub_00080470(p0, p1, p2, from, to, t, out)) {
            h.id04[h.count] = i;
            sub_000F5D40(h.pt400[h.count], out);
            h.count++;
        }
        if (sub_00080470(p1, p2, p3, from, to, t, out)) {
            h.id04[h.count] = i;
            sub_000F5D40(h.pt400[h.count], out);
            h.count++;
        }
    }
    r = r2_NearestPoint((const R2PtTable *)&h, from);
    if (r >= 0)
        r2_blk3EDC00.i10 = r2_eventAtrBody3EDC2C[r].id30;
}
