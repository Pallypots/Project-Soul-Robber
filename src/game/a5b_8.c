/* Area a5b, file 8: effect/sound list refresh (0x5C8F0). Names inferred. */
#include <stdint.h>

/* Per-file views. */
typedef struct A5bFx8 { uint32_t flags; uint8_t unk04[4]; float t08; uint8_t unk0C[0x18]; float fade24; } A5bFx8;
typedef struct A5bNode8 { struct A5bNode8 *next; uint8_t unk04[8]; A5bFx8 *fx; } A5bNode8;
typedef struct A5bList8 { int32_t count; A5bNode8 *head; } A5bList8;
/* 32 sound slots of 0x2C bytes at 0x003E5AC0; the walk is based on the id at +0x14. */
typedef struct A5bSnd8 {
    uint8_t *owner;             /* +0x00 object the sound follows (+0x70 position) */
    uint8_t  unk04[0x10];
    int32_t  id;                /* +0x14 voice id, -1 free */
    int32_t  done;              /* +0x18 */
    int32_t  vol;               /* +0x1C */
    int32_t  pan;               /* +0x20 */
    uint8_t  unk24[8];
} A5bSnd8;

extern A5bList8 r1e_fxListB3E5AAC;
extern A5bList8 r1e_fxListA3E4B60;
extern A5bSnd8  r1e_sndSlots3E5AC0[32];
extern int32_t  r1c_chan3E5AD4[];          /* &r1e_sndSlots3E5AC0[0].id, the walk base */
extern int32_t  a5b_g2DD4D8;               /* volume override, -1 none */
int  r1_TargetDot(void *a, void *b);
int  a5b_CompareDesc24(void *a, void *b);
int  a5b_WalkWith5BC90(uint8_t *obj);
int  sub_0005BC90(void *fx);
void sub_0003DB60(A5bList8 *l, void *fn, int k);  /* walk the list with fn */
void sub_0003DB40(A5bList8 *l, void *cmp);        /* sort the list */
void sub_0005A510(A5bFx8 *fx, void *fn);
void r1c_SndOwnerStop(A5bFx8 *fx);
int  sub_00199E70(int32_t id);                    /* voice still playing */
void sub_00048F10(int32_t id, int k, uint8_t *pos, int32_t vol, int32_t pan, int f);

/* 0x0005C8F0: refresh list B (walk with 0x5BB30, sort by fade, keep the
   first eight still fading in running, stop and reset the rest), walk
   list A with 0x5BC90, then for every used sound slot free it once its
   voice ends or move it to its owner's position. */
int a5b_FxRefresh05C8F0(void)
{
    A5bNode8 *n;
    A5bFx8 *fx;
    int32_t *volatile p;        /* stops cl rebasing the walk onto the owner field */
    int32_t v;
    int i, k;

    sub_0003DB60(&r1e_fxListB3E5AAC, (void *)r1_TargetDot, 0);
    sub_0003DB40(&r1e_fxListB3E5AAC, (void *)a5b_CompareDesc24);
    n = r1e_fxListB3E5AAC.head;
    for (i = 0; n; ) {
        if (n->fx->fade24 >= 1.0f)
            break;
        sub_0005A510(n->fx, (void *)sub_0005BC90);
        n = n->next;
        if (++i >= 8)
            break;
    }
    for (; n; n = n->next) {
        fx = n->fx;
        r1c_SndOwnerStop(fx);
        sub_0005A510(fx, 0);
        if (!(fx->flags & 1)) {
            fx->t08 = 0.0f;
            fx->flags |= 1;
        }
    }
    sub_0003DB60(&r1e_fxListA3E4B60, (void *)a5b_WalkWith5BC90, 0);
    p = r1c_chan3E5AD4;
    for (k = 32; k; k--, p += sizeof(A5bSnd8) / 4) {
        if (p[0] == -1)
            continue;
        if (!sub_00199E70(p[0])) {
            p[0] = -1;
            p[1] = 0;
            continue;
        }
        if (!((uint8_t **)p)[-5])
            continue;
        v = a5b_g2DD4D8;
        if (v == -1)
            v = p[2];
        sub_00048F10(p[0], 0x80, ((uint8_t **)p)[-5] + 0x70, v, p[3], 1);
    }
    return 0;
}
