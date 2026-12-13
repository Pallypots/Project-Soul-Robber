/* Area r4e, file 30: bind an animation clip to a node's bones (0x001AEBF0). Names inferred. */
#include "r4e.h"

float sub_001BBDE0(R4eClip *c);                       /* clip length */
void  sub_001ADA40(R4eBoneAnim *b, const void *data); /* bind the track data */
void  sub_000F5D40(float *d, const float *s);

/* 0x001AEBF0: bind clip c to the first min(boneCount, trackCount) bones of
   node a. Without flags 1/2 it becomes the main clip: each bone gets its
   track data, key pointers, rest pose and start key (last key when playing
   backwards), and its blend channel is cleared; flag 4 keeps the node's
   speed/state and the bones' active flag. With flag 1 or 2 it becomes the
   blend clip and only the bones' second channel is set. The main loop
   reads the rest pose through a volatile +0x40 pointer and the blend loop
   walks the bones at +0xD4 through a volatile copy, like the original. Also
   known as sub_001AEBF0. */
void r4e_ClipBind1AEBF0(R4eNode *a, R4eClip *c, uint32_t flags)
{
    R4eBoneAnim *b;
    R4eTrack *t;
    uint8_t *k;
    uint8_t *q;
    int n, keep;

    n = a->boneCount;
    if (n >= c->trackCount)
        n = c->trackCount;
    t = c->tracks;
    a->fDC = sub_001BBDE0(c);
    b = a->bones;
    a->fD8 = 0.0f;
    if (flags & 3) {
        a->clipC8 = c;
        if (n <= 0)
            return;
        q = (uint8_t *)b + 0xD4;
        do {
            uint8_t *volatile vq = q;
            R4eBoneAnim *e = (R4eBoneAnim *)(vq - 0xD4);
            if (t->keysOfs00) {
                k = (uint8_t *)c + t->keysOfs00;
                e->keysD4 = k;
                e->keyDC = k;
                e->keyE0 = k;
            } else {
                e->keysD4 = 0;
            }
            e->timeE8 = 0.0f;
            e->trackD8 = t;
            if (e->keysD4 && 0.0f > a->scaleC4)
                e->keyE4 = t->keys04 - 2;
            else
                e->keyE4 = 0;
            q += sizeof(R4eBoneAnim);
            t++;
        } while (--n);
        return;
    }
    a->clipC0 = c;
    keep = flags & 4;
    if (!keep) {
        a->iBC = 0;
        a->scaleC4 = 1.0f;
    }
    a->clipC8 = 0;
    a->iCC = 0;
    a->iD0 = 0;
    if (n <= 0)
        return;
    do {
        float *volatile vr = t->rest40;
        float *rest = vr;
        sub_001ADA40(b, (uint8_t *)rest - 0x30);
        if (t->keysOfs00) {
            k = (uint8_t *)c + t->keysOfs00;
            b->keysBC = k;
            b->keyC4 = k;
            b->keyC8 = k;
        } else {
            b->keysBC = 0;
        }
        if (!keep)
            b->activeB8 = 1;
        b->timeD0 = 0.0f;
        b->trackC0 = t;
        sub_000F5D40(b->rest120, rest);
        if (0.0f > a->scaleC4 && b->keysBC)
            b->keyCC = b->trackC0->keys04 - 2;
        else
            b->keyCC = 0;
        b->keysD4 = 0;
        b->trackD8 = 0;
        b->keyE4 = 0;
        b->timeE8 = 0.0f;
        b++;
        t++;
    } while (--n);
}
