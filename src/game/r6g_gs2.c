/* Area r6g, /GS file 2: world object pack loader (0x0007C2B0). Names inferred. */
#include "r6g.h"
#include <string.h>
#include <intrin.h>

/* Per-file views. */
typedef struct R6gWRec { char name00[8]; char name08[8]; } R6gWRec;    /* name08 doubles as an int */
typedef struct R6gWEnt {
    int32_t  size00;            /* bytes to the next entry */
    uint32_t flags04;
    int32_t  kinds08;           /* eight 4-bit record kinds, 0 ends the list */
    uint8_t  unk0C[4];
    char     name10[16];
    R6gWRec  rec20[8];
} R6gWEnt;
typedef struct R6gWHdr { uint8_t unk00[4]; int32_t count04; uint8_t unk08[8]; R6gWEnt ent10; } R6gWHdr;
typedef struct R6gWCtx {
    uint8_t unk000[0x44];
    void   *tags44;
    void   *mdlList48;
    uint8_t unk04C[4];
    void   *list50;
    void   *list54;
    void   *list58;
    uint8_t unk05C[4];
    uint8_t src60[0x1C0 - 0x60];
    int32_t grp1C0;
    uint8_t unk1C4[0x204 - 0x1C4];
    void   *list204;
} R6gWCtx;
typedef struct R6gWBone { uint8_t unk00[0x40]; uint8_t mat40[0x50]; uint32_t flags90; uint8_t unk94[0x100 - 0x94]; } R6gWBone;
typedef struct R6gWMdl {
    uint8_t  unk00[0x30];
    float    x30, y34, z38, w3C;
    uint8_t  mat40[0x50];
    uint32_t flags90;
    uint8_t  unk94[0xC0 - 0x94];
    int32_t  nBones0C0;
} R6gWMdl;
typedef struct R6gWPmtX { uint8_t unk00[0x80]; int32_t parent80; } R6gWPmtX;
typedef struct R6gWPmt { uint8_t unk00[0x14]; R6gWPmtX *x14; void *buf18; } R6gWPmt;
typedef struct R6gWPmtQ { int32_t v00; uint8_t unk04[8]; void *p0C; } R6gWPmtQ;
typedef struct R6gWLink { uint8_t unk00[0xC]; void *owner0C; } R6gWLink;
typedef struct R6gWObj {
    uint8_t  unk00[0xC];
    R6gWLink *link0C;
    void    *ref10;
    R6gWPmt *pmt14;
    void    *data18;
    uint8_t *code1C;
    R6gWMdl *mdl20;
    void    *bones24;
    uint8_t  unk28[0x34 - 0x28];
    int32_t  nTex34;
    int32_t *tex38;
} R6gWObj;
typedef struct R6gWStr5 { uint32_t w; uint8_t b; } R6gWStr5;

extern const R6gWStr5 r6g_strObj26F684;      /* "obj/" */
extern const char r6g_fmtPod26F62C[];        /* "%spod/%s.pod" */
extern const char r6g_fmtTxi26F61C[];        /* "%spod/%s.txi" */
extern const char r6g_fmtPig25FBE8[];        /* "%spig/%s.pig" */
extern const char r6g_fmtAmd26F60C[];        /* "%spod/%s.amd" */
extern const char r6g_fileWorld26F5A4[];     /* "\Project\nightmareXbox\app\world.c" */
extern const char r6g_fmtTxa25FC40[];        /* "%stex_anim/%s.txa" */
extern const char r6g_fmtPmt26F5EC[];        /* "%spmt/%s.pmt" */
extern const char r6g_fmtTxt26F5DC[];        /* "%spmt/%s.txt" */
extern const char r6g_fmtMlb25FBF8[];        /* "%spmt/%s.mlb" */
extern int32_t r6g_g3E92D8;
extern uint8_t r6g_blk42C7E0[], r6g_blk42C920[], r6g_blk42C880[], r6g_blk42C9A0[], r6g_blk42C9E0[];

void *sub_001C7DB0(void *dst, const void *src, unsigned n);
int   sub_001BC050(void *h, int i);
int   sub_00084C30(int name);
void *sub_0007AE30(R6gWCtx *w, int n, int kind, const char *name);
uint8_t *sub_001B2DA0(void *hdr, uint8_t *dst, void *pod, int a);
void  sub_001BB810(void *m);
void  sub_001BB8B0(void *m, void *blk, void *src, int a, int b, void *hdr);
void  sub_001BBBA0(void *bones, void *m);
void  sub_001BB8E0(void *m, int32_t *tex);
void  sub_001BB990(void *m, int a, int b);
void  sub_001BBA00(void *m, int mode, int c);
void  sub_001AD8B0(void *d, const void *s, float a);
void  sub_001AD910(void *d, const void *s, float a);
int   sub_00084C50(const char *name);
void  sub_00084C70(int id, int v);
void  sub_00075150(void *m, int id, void *file);
void  sub_00074DF0(void *m, int id, const char *name);
void *sub_00080F90(void *l, void *pod, void *m, int n);
void  sub_00081F60(void *l, int n, void *blk);
void  sub_00081F90(void *l, int n, int grp);
void  sub_001B2FE0(void *m);
void  sub_001B8E10(void *bones, void *m);
void  sub_001B3110(void *m, int32_t *tex);
void  sub_001B3210(void *m, int a, int b);
void  sub_001B1540(void *m, int mode, int c);
int   sub_00083480(void *p, const char *path);
int   sub_00083520(void *p, const char *path);
int   sub_00083820(void *p, const char *path);
R6gWPmtQ *sub_00083140(void *p, int i);
int   sub_001BBDD0(void *p);
void  sub_000831A0(void *p, int i, int v);
void  sub_0003D880(void *l, void *link);

/* 0x0007C2B0: load the objects listed in a world pack header. path is the pack file
   (its folder is the base; flag 2 entries use the folder's obj/ subfolder). Per entry:
   load the .pod (+ .txi texture list with .pig fallbacks, or .amd), create the object,
   build its draw code, then by kind make a model (0/3), a node model (1) or a plain
   reference (4/5), applying the entry's texture, animation and pmt records.
   regargs: path=ECX. */
int r6g_WorldObjLoad7C2B0(const char *path, R6gWCtx *w, R6gWHdr *hdr)
{
    char sub[256];
    char dir[256];
    char buf[256];
    char nm6[12], nmA[12], nmB[12], nm4[12], cA[12], cB[12], c6[12], c4[12];
    int32_t texb[256];
    int32_t texa[256];
    R6gWEnt *e;
    R6gWObj *obj;
    R6gWMdl *m;
    uint8_t *bones;
    uint8_t *hdr30;
    uint8_t *code;
    char *base;
    void *pod;
    void *txi;
    void *tag;
    void *blkA, *blkB;
    R6gWRec *rec;
    R6gWPmtQ *q;
    uint32_t f;
    int n, i, j, k, sh, mode, tid, r, t;
    volatile int kind, fmt, ntex, m1, m2;
    volatile uint32_t b80;
    void *lst;
    char *d;

    for (i = strlen(path); i >= 0 && path[i] != '/'; i--)
        ;
    __stosd((unsigned long *)dir, 0, sizeof dir / 4);
    sub_001C7DB0(dir, path, i + 1);
    __stosd((unsigned long *)sub, 0, sizeof sub / 4);
    strcpy(sub, dir);
    for (d = sub; *d; d++)
        ;
    *(R6gWStr5 *)d = r6g_strObj26F684;

    e = &hdr->ent10;
    for (n = 0; n < hdr->count04; n++) {
        f = e->flags04;
        if (f & 1)
            kind = 3;
        else if (f & 2)
            kind = 1;
        else if (f & 4)
            kind = 4;
        else
            kind = (f & 8) ? 5 : 0;
        base = kind == 1 ? sub : dir;
        switch (kind) {
        case 0: case 1: case 3:
            sub_0007E0A0(buf, r6g_fmtPod26F62C, base, e->name10);
            pod = sub_00037570(buf, 0x40);
            if (!pod) {
                e = (R6gWEnt *)((uint8_t *)e + e->size00);
                continue;
            }
            sub_0007E0A0(buf, r6g_fmtTxi26F61C, base, e->name10);
            txi = sub_00037570(buf, 0x40);
            if (!txi)
                goto notex;
            t = (int)(intptr_t)sub_0008FF80(txi);
            ntex = t;
            for (j = 0; j < ntex; j++) {
                texa[j] = 0;
                r = sub_00084C30(sub_001BC050(txi, j));
                if (r < 0) {
                    sub_0007E0A0(buf, r6g_fmtPig25FBE8, base, sub_001BC050(txi, j));
                    texa[j] = (int32_t)(intptr_t)sub_00037570(buf, 0x40);
                    if (texa[j])
                        r = sub_00084C00((void *)(intptr_t)texa[j], 0);
                    else
                        r = 0;
                }
                texb[j] = r;
            }
            break;
        case 4: case 5:
            sub_0007E0A0(buf, r6g_fmtAmd26F60C, base, e->name10);
            pod = sub_00037570(buf, 0x40);
            if (!pod) {
                e = (R6gWEnt *)((uint8_t *)e + e->size00);
                continue;
            }
        notex:
            ntex = 0;
            break;
        }

        obj = sub_0007AE30(w, n, kind, e->name10);
        t = ntex;
        obj->nTex34 = t;
        if (t > 0) {
            obj->tex38 = sub_00053AB0(t * 4, r6g_fileWorld26F5A4, 0x10C7);
            for (j = 0; j < t; j++)
                obj->tex38[j] = texb[j];
        }
        if (kind == 3)
            fmt = 1;
        else if (e->flags04 & 0x10)
            fmt = 0xE;
        else if (e->flags04 & 0x20)
            fmt = 0xC;
        else if (e->flags04 & 0x40)
            fmt = 0xC;
        else
            b80 = e->flags04 & 0x80;
            fmt = (-(uint32_t)(b80 != 0) & 4) + 3;
        if (e->flags04 & 0x100)
            fmt--;
        tag = sub_000847F0(w->tags44, fmt);
        f = e->flags04;
        m1 = 0x44;
        m2 = 0;
        if (f & 0x40) {
            m1 = 0xA8;
            m2 = 0x80;
        } else if (f & 0x400) {
            m1 = 0x48;
            m2 = 0;
        } else if (f & 0x800) {
            m1 = 0x42;
            m2 = 0;
        } else if (f & 0x3000) {
            m1 = 0xA;
            m2 = 0;
        } else if (f & 0xC000) {
            m1 = 0x88;
            m2 = 0;
        }
        mode = 0x5000D;
        if (fmt == 0xE || fmt == 0xD || (f & 0x200))
            mode = 0x51001;
        else if (f & 0xA000)
            mode = 0x5040D;
        if (f & 0x20000) {
            if (f & 0x40000) {
                blkA = r6g_blk42C7E0;
                blkB = r6g_blk42C920;
            } else
                blkA = blkB = (f & 0x80000) ? r6g_blk42C880 : r6g_blk42C7E0;
        } else {
            if (f & 0x40000) {
                blkA = r6g_blk42C9A0;
                blkB = r6g_blk42C9E0;
            } else
                blkA = blkB = (f & 0x80000) ? r6g_blk42C880 : r6g_blk42C9A0;
        }

        hdr30 = sub_00053AB0(0x30, r6g_fileWorld26F5A4, 0x112D);
        code = sub_00053B70(r6g_fileWorld26F5A4, 0x1131);
        sub_00053890(code, sub_001B2DA0(hdr30, code, pod, r6g_g3E92D8) - code);
        obj->code1C = code;
        obj->data18 = hdr30;

        switch (kind) {
        case 0:
            m = sub_00053AB0(0xE8, r6g_fileWorld26F5A4, 0x1142);
            sub_001BB810(m);
            sub_001BB8B0(m, blkA, w->src60, 0, 0, hdr30);
            obj->mdl20 = m;
            bones = sub_00053AB0(m->nBones0C0 << 8, r6g_fileWorld26F5A4, 0x114A);
            sub_001BBBA0(bones, m);
            obj->bones24 = bones;
            if (ntex > 0)
                sub_001BB8E0(m, texb);
            sub_001BB990(m, m1, m2);
            sub_001BBA00(m, mode, 0);
            sub_001B2020(tag, m);
            sub_001AD8B0(m, m, 0);
            sub_001AD8E0(m, m, 0);
            sub_001AD910(m, m, 0);
            m->x30 = 0.0f;
            m->y34 = 0.0f;
            m->z38 = 0.0f;
            m->w3C = 1.0f;
            sub_001ADA40(m->mat40, m);
            m->flags90 |= 0x40;
            for (j = 0; j < m->nBones0C0; j++) {
                sub_001AD940(((R6gWBone *)bones)[j].mat40);
                ((R6gWBone *)bones)[j].flags90 |= 0x40;
            }
            rec = e->rec20;
            for (sh = 0; sh < 0x20; sh += 4, rec++) {
                k = (e->kinds08 >> sh) & 0xF;
                if (k == 0)
                    break;
                switch (k) {
                case 4:
                    sub_001C7DB0(nm4, rec->name00, 8);
                    sub_00074DF0(obj->mdl20, sub_00084C50(nm4), rec->name08);
                    break;
                case 5:
                    sub_001C7DB0(nmA, rec->name00, 8);
                    sub_001C7DB0(nmB, rec->name08, 8);
                    tid = sub_00084C50(nmA);
                    sub_0007E0A0(buf, r6g_fmtTxa25FC40, base, nmB);
                    sub_00075150(obj->mdl20, tid, sub_00037570(buf, 0x40));
                    break;
                case 6:
                    sub_001C7DB0(nm6, rec->name00, 8);
                    sub_00084C70(sub_00084C50(nm6), *(int32_t *)rec->name08);
                    break;
                }
            }
            obj->ref10 = sub_00080F90(w->mdlList48, pod, m, n);
            if (blkA != blkB)
                sub_00081F60(w->mdlList48, n, blkB);
            if (e->flags04 & 0x10000)
                sub_00081F90(w->mdlList48, n, w->grp1C0);
            goto next;
        case 1:
            m = sub_00053AB0(0xF0, r6g_fileWorld26F5A4, 0x11D3);
            sub_001B2FE0(m);
            sub_001BB8B0(m, blkB, w->src60, 0, 0, hdr30);
            obj->mdl20 = m;
            bones = sub_00053AB0(m->nBones0C0 * 0x108, r6g_fileWorld26F5A4, 0x11DB);
            sub_001B8E10(bones, m);
            obj->bones24 = bones;
            if (ntex > 0)
                sub_001B3110(m, texb);
            sub_001B3210(m, m1, m2);
            sub_001B1540(m, mode, 0);
            sub_001B2020(tag, m);
            sub_001AD8B0(m, m, 0);
            sub_001AD8E0(m, m, 0);
            sub_001AD910(m, m, 0);
            m->x30 = 0.0f;
            m->y34 = 0.0f;
            m->z38 = 0.0f;
            m->w3C = 1.0f;
            rec = e->rec20;
            for (sh = 0; sh < 0x20; sh += 4, rec++) {
                k = (e->kinds08 >> sh) & 0xF;
                if (k == 0)
                    break;
                switch (k) {
                case 1: case 2: case 3: {
                    void *nd = sub_00053AB0(0xE0, r6g_fileWorld26F5A4, 0x120A);
                    sub_001AE970(nd);
                    obj->pmt14 = sub_00083030(nd, n, obj);
                    if (k == 1) {
                        sub_0007E0A0(buf, r6g_fmtPmt26F5EC, base, rec);
                        r = sub_00083480(obj->pmt14, buf);
                    } else if (k == 2) {
                        sub_0007E0A0(buf, r6g_fmtTxt26F5DC, base, rec);
                        sub_00013040();
                        r = sub_00083520(obj->pmt14, buf);
                        sub_000130C0();
                    } else {
                        sub_0007E0A0(buf, r6g_fmtMlb25FBF8, base, rec);
                        r = sub_00083820(obj->pmt14, buf);
                    }
                    if (obj->pmt14 && r) {
                        q = sub_00083140(obj->pmt14, 0);
                        obj->pmt14->buf18 = sub_00053AB0(sub_001BBDD0(q->p0C) * 0x130, r6g_fileWorld26F5A4, 0x1233);
                        sub_000831A0(obj->pmt14, 0, q->v00);
                        sub_00083160(obj->pmt14, obj->mdl20);
                        if (obj->pmt14->x14->parent80 == 0)
                            sub_001B2020(sub_000847F0(w->tags44, 0x11), obj->pmt14->x14);
                    }
                    break;
                }
                case 4:
                    sub_001C7DB0(c4, rec->name00, 8);
                    sub_00074DF0(obj->mdl20, sub_00084C50(c4), rec->name08);
                    break;
                case 5:
                    sub_001C7DB0(cA, rec->name00, 8);
                    sub_001C7DB0(cB, rec->name08, 8);
                    tid = sub_00084C50(cA);
                    sub_0007E0A0(buf, r6g_fmtTxa25FC40, base, cB);
                    sub_00075150(obj->mdl20, tid, sub_00037570(buf, 0x40));
                    break;
                case 6:
                    sub_001C7DB0(c6, rec->name00, 8);
                    sub_00084C70(sub_00084C50(c6), *(int32_t *)rec->name08);
                    break;
                }
            }
            e = (R6gWEnt *)((uint8_t *)e + e->size00);
            continue;
        case 3:
            m = sub_00053AB0(0xE8, r6g_fileWorld26F5A4, 0x128E);
            sub_001BB810(m);
            sub_001BB8B0(m, blkA, w->src60, 0, 0, hdr30);
            obj->mdl20 = m;
            bones = sub_00053AB0(m->nBones0C0 << 8, r6g_fileWorld26F5A4, 0x1296);
            sub_001BBBA0(bones, m);
            obj->bones24 = bones;
            if (ntex > 0)
                sub_001BB8E0(m, texb);
            sub_001BB990(m, m1, m2);
            sub_001BBA00(m, mode, 0);
            sub_001B2020(tag, m);
            sub_001AD8B0(m, m, 0);
            sub_001AD8E0(m, m, 0);
            sub_001AD910(m, m, 0);
            m->x30 = 0.0f;
            m->y34 = 0.0f;
            m->z38 = 0.0f;
            m->w3C = 1.0f;
            rec = e->rec20;
            for (sh = 0; sh < 0x20; sh += 4, rec++) {
                k = (e->kinds08 >> sh) & 0xF;
                if (k == 0)
                    break;
                switch (k) {
                case 4:
                    sub_001C7DB0(nm4, rec->name00, 8);
                    sub_00074DF0(obj->mdl20, sub_00084C50(nm4), rec->name08);
                    break;
                case 5:
                    sub_001C7DB0(nmA, rec->name00, 8);
                    sub_001C7DB0(nmB, rec->name08, 8);
                    tid = sub_00084C50(nmA);
                    sub_0007E0A0(buf, r6g_fmtTxa25FC40, base, nmB);
                    sub_00075150(obj->mdl20, tid, sub_00037570(buf, 0x40));
                    break;
                case 6:
                    sub_001C7DB0(nm6, rec->name00, 8);
                    sub_00084C70(sub_00084C50(nm6), *(int32_t *)rec->name08);
                    break;
                }
            }
            obj->ref10 = sub_00080F90(w->list50, pod, m, n);
            if (blkA != blkB)
                sub_00081F60(w->list50, n, blkB);
            obj->link0C = sub_00053AB0(0x10, r6g_fileWorld26F5A4, 0x1304);
            obj->link0C->owner0C = obj;
            sub_0003D880(w->list204, obj->link0C);
            goto next;
        case 4:
            lst = w->list54;
            goto ref;
        case 5:
            lst = w->list58;
        ref:
            obj->ref10 = sub_00080F90(lst, pod, 0, n);
        default:
        next:
            e = (R6gWEnt *)((uint8_t *)e + e->size00);
        }
    }
    return 1;
}
