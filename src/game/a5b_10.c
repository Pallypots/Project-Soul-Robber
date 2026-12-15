/* Area a5b, file 10: debug light list menu (0x0005E2B0). Names inferred. */
#include "a5b.h"

/* Per-file views. */
typedef struct A5bLMenu {
    uint8_t unk00[4];
    int32_t cur04;              /* selected row */
    int32_t count08;            /* rows */
    int32_t top0C;              /* first row shown */
    int32_t shown10;            /* rows shown */
    uint8_t unk14[4];
    int32_t x18, y1C;
    uint8_t unk20[8];
    int32_t pad28;
    void   *sel2C;
    void   *page30;
} A5bLMenu;
typedef struct A5bLCore {       /* light parameters, 0x450 bytes */
    int32_t  kind000;
    float    t004;
    uint8_t  unk008[8];
    int32_t  on010;
    float    rate014;
    uint8_t  unk018[8];
    float   *pos020;
    uint8_t  unk024[0x150 - 0x24];
    float    pos150[4];
    int32_t  type160;
    int32_t  arg164;
    uint8_t  unk168[0x174 - 0x168];
    int32_t  flag174;
    uint8_t  unk178[0x450 - 0x178];
} A5bLCore;
typedef struct A5bLight {
    struct A5bLight *next00;
    uint8_t  unk04[0xC];
    int32_t  color10;
    uint8_t  unk14[0xC];
    A5bLCore core20;
} A5bLight;
typedef struct A5bLList { int32_t n00; A5bLight *first04; } A5bLList;
typedef struct A5bLMat { float m[4][4]; } A5bLMat;
typedef struct A5bLStage {
    uint8_t   unk000[0x174];
    float     pos174[4];
    float     off184[4];
    uint8_t   unk194[0x1F0 - 0x194];
    A5bLList *lights1F0;
    uint8_t   unk1F4[0x20C - 0x1F4];
    int32_t   a20C;
    int32_t   b210;
} A5bLStage;

extern A5bLStage *a5b_stageL42C8E4;
extern const char a5b_fmtLight26CDAC[];    /* "%02d: [0x%04x] %s:0x%02x" */
extern const char a5b_fmtNum26CDA4[];      /* "%02d: " */
extern const char a5b_strNew26CD9C[];      /* "(new)" */
extern const char a5b_strDash26CD90[];     /* "--------" */
extern const char a5b_strSave26C9C0[];     /* "Save" */
extern const void *const a5b_page2DD63C[];

void  sub_0005C3E0(A5bLList *l);
void  sub_00048270(void);
void *sub_0003E460(void *ctx, int x, int y, int *px, int *py, void *m);
void *sub_0003E550(void *ctx, int x, int y, int *px, int *py, void *m);
void *sub_0003E5B0(void *ctx, int x, int y, int *px, int *py, void *m);
void *sub_0003E610(void *ctx, int x, int y, int *px, int *py, int sel, int z, const char *fmt, ...);
void *sub_0005D400(void *ctx, A5bLMat *m, uint32_t color);
const char *sub_00048500(int v);
void  sub_0003D8C0(A5bLight *e);
void  sub_0005C6D0(A5bLList *l, int a, int b);
void  sub_0005CC50(A5bLight *e);
void  sub_0003D880(void *l, void *e);
void  sub_0005BE80(A5bLCore *c);
void  sub_0005BEB0(float *v);
void  sub_001AD7E0(float *d, const float *s);
void  sub_001ADBA0(float *d, const float *s, float k);
void  sub_001ADAF0(float *d, const float *a, const float *b);
uint32_t sub_0004ECF0(int pad);
uint32_t sub_0004ECD0(int pad);

static __forceinline A5bLight *a5b_LightAt(A5bLList *l, int n)
{
    A5bLight *e;
    int k;
    for (e = l->first04, k = 0; e; e = e->next00, k++)
        if (k == n)
            return e;
    return 0;
}

/* 0x0005E2B0: debug light list menu: one row per light (color and type) plus
   (new), two separators and Save. Mode 1 edits the selected light (A: open its page,
   left/right: color -/+ 1 or 16 with R held, clamped -1..0x400; B: delete) or runs
   the extra row (new light at the camera / save); mode 2 draws the list and marks
   the selected light. */
void *a5b_LightMenu5E2B0(void *ret, A5bLMenu *it, int mode)
{
    A5bLMat m;
    float v[4];
    A5bLStage *st;
    A5bLList *l;
    A5bLight *e;
    A5bLCore *c;
    const char *fmt;
    void *s;
    int x, y, j, k, step, dir;
    volatile uint32_t b8, b2000;

    if (mode == 0)
        ret = sub_0003F780(ret, it, 0);
    st = a5b_stageL42C8E4;
    if (!st->lights1F0) {
        st->lights1F0 = sub_00053AB0(0x20, 0, 0x2D7);
        sub_0005C3E0(st->lights1F0);
    }
    l = st->lights1F0;
    it->count08 = l->n00 + 4;
    switch (mode) {
    case 0:
        return ret;
    case 1:
        if (sub_0003F770(it))
            return ret;
        if (it->cur04 < l->n00) {
            if (sub_0004ECE0(it->pad28) & 0x20) {
                e = a5b_LightAt(l, it->cur04);
                if (!e)
                    return ret;
                it->sel2C = &e->core20;
                sub_0003F9C0(it->page30, a5b_page2DD63C);
                return ret;
            }
            if (sub_0004ECF0(it->pad28) & 0xA000) {
                e = a5b_LightAt(l, it->cur04);
                if (!e)
                    return ret;
                b8 = sub_0004ECD0(it->pad28) & 8;
                step = (-(uint32_t)(b8 != 0) & 0xF) + 1;
                b2000 = sub_0004ECF0(it->pad28) & 0x2000;
                dir = (-(uint32_t)(b2000 != 0) & 2) - 1;
                if (step > 0)
                    e->color10 += dir * step;
                if (e->color10 > 0x400) {
                    e->color10 = 0x400;
                    return ret;
                }
                if (dir < 0 && e->color10 < 0) {
                    e->color10 = -1;
                    return ret;
                }
                if (dir > 0 && e->color10 < 0)
                    e->color10 = 0;
                return ret;
            }
            if (sub_0004ECE0(it->pad28) & 0x10) {
                e = a5b_LightAt(l, it->cur04);
                if (!e)
                    return ret;
                sub_0003D8C0(e);
            }
            return ret;
        }
        switch (it->cur04 - l->n00) {
        case 0:
            if (sub_0004ECE0(it->pad28) & 0x20) {
                e = sub_00053AB0(0x470, 0, 0x32C);
                if (e) {
                    c = &e->core20;
                    sub_0005CC50(e);
                    sub_0003D880(l, e);
                    sub_0005BE80(c);
                    sub_0005BEB0(c->pos150);
                    c->t004 = 0.0f;
                    c->kind000 = 0;
                    c->on010 = 1;
                    c->rate014 = 0.1f;
                    c->pos020 = c->pos150;
                    c->flag174 = 1;
                    sub_001AD7E0(v, a5b_stageL42C8E4->pos174);
                    sub_001ADBA0(v, v, 50.0f);
                    sub_001ADAF0(c->pos150, v, a5b_stageL42C8E4->off184);
                    c->pos150[3] = 1.0f;
                }
            }
            return ret;
        case 2:
            if (sub_0004ECE0(it->pad28) & 0x20)
                sub_0005C6D0(a5b_stageL42C8E4->lights1F0, a5b_stageL42C8E4->a20C, a5b_stageL42C8E4->b210);
            return ret;
        }
        return ret;
    case 2:
        if (it->cur04 < l->n00) {
            e = a5b_LightAt(l, it->cur04);
            if (e) {
                sub_001AD940(&m);
                sub_000F5D40(m.m[3], e->core20.pos150);
                ret = sub_0005D400(ret, &m, 0xFF202040);
            }
        }
        x = it->x18;
        y = it->y1C;
        s = sub_0003E460(ret, x, y, &x, &y, it);
        s = sub_0003E550(s, x, y, &x, &y, it);
        e = l->first04;
        for (k = it->top0C; k > 0; k--)
            if (e)
                e = e->next00;
        for (j = it->top0C; j < it->count08; j++) {
            if (j >= it->top0C + it->shown10)
                break;
            if (j < l->n00) {
                if (e) {
                    s = sub_0003E610(s, x, y, &x, &y, j == it->cur04, 1, a5b_fmtLight26CDAC, j,
                                     e->color10 & 0xFFFF, sub_00048500(e->core20.type160), e->core20.arg164);
                    e = e->next00;
                } else
                    s = sub_0003E610(s, x, y, &x, &y, j == it->cur04, 1, a5b_fmtNum26CDA4, j);
            } else {
                switch (j - l->n00) {
                case 0: fmt = a5b_strNew26CD9C; break;
                case 1: fmt = a5b_strDash26CD90; break;
                case 2: fmt = a5b_strSave26C9C0; break;
                case 3: fmt = a5b_strDash26CD90; break;
                default: continue;
                }
                s = sub_0003E610(s, x, y, &x, &y, j == it->cur04, 0, fmt);
            }
        }
        ret = sub_0003E5B0(s, x, y, &x, &y, it);
        return ret;
    default:
        ret = sub_0003F780(ret, it, mode);
        return ret;
    }
}
