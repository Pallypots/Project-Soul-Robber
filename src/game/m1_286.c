/* Area m1, file 286: overlap tests. Names inferred. */
#include <stdint.h>

typedef struct M1Bd286 { uint8_t unk00[0xC]; uint32_t flagsC; uint8_t unk10[0x50]; float pos60[4]; uint8_t unk70[0x30];
    float offA0[3]; uint8_t unkAC[4]; float rB0, hB4; float pivotB8[4]; uint8_t unkC8[0xC];
    void (*onPushD4)(struct M1Bd286 *self, struct M1Bd286 *other, int moved); uint8_t unkD8[0x50]; uint32_t flags128; } M1Bd286;
void sub_000F5D40(float *d, const float *s);
void sub_001AD9F0(float *d, const float *a, const float *b);   /* d = a - b */
float sub_00082D70(const float *v);                           /* length */

/* 0x0001BDC0: gap between bodies a and b: -1 when their height ranges do not overlap; otherwise store both
   centres (pos + offset) and the flat direction from a to b, and return the sum of radii minus the flat
   distance (positive when they overlap). regargs: a=EDI, b=ESI, ca=ECX, dir=EBX; stack arg (cb). */
__declspec(noinline) float m1_BodyGap1BDC0(M1Bd286 *a, M1Bd286 *b, float *ca, float *dir, float *cb)
{
    float pa[4], pb[4];
    pa[0] = a->pos60[0] + a->offA0[0];
    pa[2] = a->pos60[2] + a->offA0[2];
    pa[3] = a->pos60[3];
    pb[0] = b->offA0[0] + b->pos60[0];
    pb[2] = b->pos60[2] + b->offA0[2];
    pb[3] = b->pos60[3];
    pb[1] = b->pos60[1] + b->offA0[1];
    pa[1] = a->pos60[1] + a->offA0[1];
    if (b->hB4 + pb[1] > pa[1]) return -1.0f;
    if (a->hB4 + pa[1] > pb[1]) return -1.0f;
    sub_000F5D40(ca, pa);
    sub_000F5D40(cb, pb);
    pa[1] = 0.0f;
    pb[1] = 0.0f;
    sub_001AD9F0(dir, pb, pa);
    return (a->rB0 + b->rB0) - sub_00082D70(dir);
}

extern float a50_frameUnits;   /* 0x0042C858 */
extern float m1_pushMax2807A0;  /* 0x002807A0 (0.8) */
void sub_001AD7E0(float *out, const float *in);               /* normalise */
void sub_001ADBA0(float *d, const float *s, float k);         /* d = s * k */
float sub_001AD9D0(const float *a, const float *b);           /* dot */
/* second names for the same two routines: keeps cl from merging the one-sided pushes
   into the shared one (documented idiom) */
void r4e_VecScale4(float *d, const float *s, float k);        /* 0x001ADBA0 */
void r4e_VecSub4(float *d, const float *a, const float *b);   /* 0x001AD9F0 */

/* 0x0001BEE0: push overlapping bodies a and b apart: the overlap (capped at 0.8 per frame unit) moves
   whichever bodies face the contact (their centre is on the near side of their pivot), shared by those
   facing amounts when both do; moved bodies get pos w = 1. Unless either has flag 0x400, both get flag 1
   of +0x128 and their +0xD4 callback (self, other, moved). Stack args (a b). */
void m1_BodyPush1BEE0(M1Bd286 *a, M1Bd286 *b)
{
    float ca[4], cb[4], d[4], n[4], m[4];
    float g, sa, sb;
    int ma, mb;
    g = m1_BodyGap1BDC0(a, b, ca, d, cb);
    if (0.0f >= g) return;
    if (g > a50_frameUnits * m1_pushMax2807A0) g = a50_frameUnits * m1_pushMax2807A0;
    ma = 0;
    mb = 0;
    if (!(a->flagsC & 0x400) && !(b->flagsC & 0x400)) {
        sub_001AD7E0(n, d);
        sub_001ADBA0(m, n, -1.0f);
        sb = 0.0f;
        sa = 0.0f;
        sub_001AD9F0(d, ca, a->pivotB8);
        if (sub_00082D70(d) > 0.0f) sa = sub_001AD9D0(d, n);
        sub_001AD9F0(d, cb, b->pivotB8);
        if (sub_00082D70(d) > 0.0f) sb = sub_001AD9D0(d, m);
        if (sa <= 0.0f) {
            if (sb <= 0.0f) return;
            r4e_VecScale4(d, m, g);
            r4e_VecSub4(b->pos60, b->pos60, d);
            mb = 1;
        } else if (sb <= 0.0f) {
            r4e_VecScale4(d, n, g);
            r4e_VecSub4(a->pos60, a->pos60, d);
            ma = 1;
        } else {
            sa = sa / (sa + sb);
            sub_001ADBA0(d, n, sa * g);
            sub_001AD9F0(a->pos60, a->pos60, d);
            sub_001ADBA0(d, m, (1.0f - sa) * g);
            sub_001AD9F0(b->pos60, b->pos60, d);
            ma = 1;
            mb = 1;
        }
        a->pos60[3] = 1.0f;
        b->pos60[3] = 1.0f;
    }
    a->flags128 |= 1;
    b->flags128 |= 1;
    a->onPushD4(a, b, ma);
    b->onPushD4(b, a, mb);
}

typedef struct M1Sv286 { uint8_t unk00[4]; int32_t ver4; uint32_t n8; uint8_t unkC[4]; uint8_t data10[1]; } M1Sv286;
void *sub_00053AB0(uint32_t size, int32_t a, int32_t tag);    /* allocate */
void sub_00053880(void *p);                                   /* free */
void sub_000187E0(uint8_t *d, const uint8_t *s);              /* regargs: d=EBX; convert a v1 record (0x540 bytes) */
void sub_00018840(uint8_t *d, const uint8_t *s);              /* regargs: d=EBX; convert a v2 record (0x550 bytes) */
void m1_RecCopy188E0(uint8_t *d, const uint8_t *s);           /* regargs: d=EBX; copy a v3 record (0x560 bytes) */
void sub_000195F0(uint8_t *d);                               /* reset a record */

/* 0x000189C0: load h's record array into a new buffer of max(n, 64) 0x560-byte records, converting from
   format versions 1-3 (record sizes 0x540, 0x550, 0x560); an unknown version frees the buffer and gives 0.
   Unused records are reset. Returns the buffer. */
uint8_t *m1_LoadRecords189C0(M1Sv286 *h)
{
    int32_t ver = h->ver4;
    uint32_t n = h->n8, cap = 0x40, k, z = 0;
    uint8_t *buf, *d;
    const uint8_t *s;
    if (n >= 0x40) cap = n;
    buf = sub_00053AB0(cap * 0x560, 0, 0x9B);
    switch (ver) {
    case 1:
        s = h->data10;
        d = buf;
        if (n > *(volatile uint32_t *)&z) {
            k = n;
            do {
                sub_000187E0(d, s);
                d += 0x560;
                s += 0x540;
            } while (--k);
        }
        break;
    case 2:
        s = h->data10;
        d = buf;
        if (n > *(volatile uint32_t *)&z) {
            k = n;
            do {
                sub_00018840(d, s);
                d += 0x560;
                s += 0x550;
            } while (--k);
        }
        break;
    case 3:
        d = buf;
        if (n > *(volatile uint32_t *)&z) {
            k = n;
            do {
                m1_RecCopy188E0(d, d + (h->data10 - buf));
                d += 0x560;
            } while (--k);
        }
        break;
    default:
        sub_00053880(buf);
        buf = 0;
        break;
    }
    if (n < cap) {
        d = buf + n * 0x560;
        k = cap - n;
        do {
            sub_000195F0(d);
            d += 0x560;
        } while (--k);
    }
    return buf;
}

uint8_t *sub_000189C0(M1Sv286 *h);   /* m1_LoadRecords189C0 under its address name, so cl calls it instead of inlining */

typedef struct M1Key286 {      /* 0x50 bytes */
    float   f00, f04, f08, f0C;
    uint8_t unk10[0x50 - 0x10];
} M1Key286;

typedef struct M1Rec286 {      /* 0x560 bytes */
    uint8_t  unk00[0x10];
    uint32_t n10;              /* +0x10 key count */
    uint8_t  unk14[0x30 - 0x14];
    M1Key286 key30[(0x560 - 0x30) / 0x50];
    uint8_t  unk530[0x560 - 0x30 - 16 * 0x50];
} M1Rec286;

typedef struct M1SvSlot286 {   /* 0x0C bytes */
    M1Rec286 *rec00;
    uint32_t  n04;
    M1Rec286 *cur08;
} M1SvSlot286;

typedef struct M1SvSet286 {
    uint8_t     unk000[0x244];
    M1SvSlot286 slot244[4];    /* +0x244 */
} M1SvSet286;

/* 0x00018710: attach save block h ("CAM" magic; spins until it is set) to
   slot i: version 4 uses the block's records in place, older versions are
   converted by 0x000189C0 (at least 64 records). Then reset every key of
   every record to (0, 1, 0, 0). The original addresses cur08 as
   (i * 3 + 0x93) * 4 from s; volatile steps keep that form. */
void m1_SaveAttach18710(M1SvSet286 *s, int i, M1Sv286 *h)
{
    M1SvSlot286 *t;
    M1Rec286 **cur;
    M1Rec286 *r;
    float *q;                   /* walks the keys at f08, as the original does */
    uint32_t j, m;
    volatile int v;
    while (*(volatile uint32_t *)h != 0x4D4143)
        ;
    v = i * 3;
    v = v + 0x93;
    cur = (M1Rec286 **)((uint8_t *)s + v * 4);
    *cur = 0;
    if (h->ver4 != 4) {
        t = &s->slot244[i];
        t->n04 = h->n8;
        if (h->n8 < 0x40)
            t->n04 = 0x40;
        r = (M1Rec286 *)sub_000189C0(h);
        t->rec00 = r;
        *cur = r;
    } else {
        t = &s->slot244[i];
        t->n04 = h->n8;
        t->rec00 = (M1Rec286 *)h->data10;
    }
    r = t->rec00;
    for (j = 0; j < t->n04; j++, r++) {
        q = &r->key30[0].f08;
        for (m = 0; m < r->n10; m++, q += 0x50 / 4) {
            q[1] = 0.0f;                /* f0C */
            q[0] = 0.0f;                /* f08 */
            q[-2] = 0.0f;               /* f00 */
            q[-1] = 1.0f;               /* f04 */
        }
    }
}
