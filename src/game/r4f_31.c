/* Area r4f: music fade table update at 0x001ACCE0 (r4f_31). Names inferred. */
#include "r4f.h"

extern R4fTrackFade r4f_fades40C880[11];   /* 0x0040C880, 11 x 0x3C bytes */
extern int32_t  r4d_drvMode40E348;
extern void    *r4d_drvDev40E690;
void OOG_STDCALL sub_00223F9C(void);
int  OOG_STDCALL sub_00222573(void *dev, void *a, void *b);

/* 0x001ACCE0: for every active fade entry, finds the music track playing
   its id (returns 0 if none); when the track is still live, either stops
   it (all parts silent and a stop was asked, or the driver reports the
   track done) and frees the entry, or steps the fade. Then returns 1 if
   track id is still flagged playing on any track. */
int r4f_FadeUpdate1ACCE0(int id)
{
    R4fTrackFade *e;
    R4fMusTrack *t;
    R4fTrackFade *volatile f;
    const R4fFadePart *p;
    int i, j, n, x, z, k;

    sub_00223F9C();
    for (x = 0; x < 11; x++) {
        e = &r4f_fades40C880[x];
        r4d_drvMode40E348 = e->mode04;
        if (e->id00 == -1)
            continue;
        k = e->f08;
        t = r4f_mus40E358;
        for (i = 0; i < 4; i++, t++)
            if (t->id24 == k)
                break;
        if (i == 4)
            return 0;
        if (t->cue00 == -1)
            continue;
        f = &r4f_fades40C880[i];   /* volatile: keeps the table index unfolded */
        n = f->n14;
        z = 0;
        p = &f->part1C[0];
        for (j = n; j > 0; j--, p++)
            if (p->cur == 0)
                z++;
        if (z == n && e->unk10[0] == 1) {
            r4f_MusStop(e->id00, k);
        } else if (!sub_00222573(r4d_drvDev40E690, &t->w2C, &t->unk3C[0x48 - 0x3C])) {
            r4f_MusStop(e->id00, e->f08);
        } else {
            r4f_TrackFadeStep(e);
            continue;
        }
        e->id00 = -1;
        e->f08 = -1;
        e->unk10[0] = 0;
    }
    sub_00223F9C();
    t = r4f_mus40E358;
    for (i = 0; i < 4; i++, t++)
        if (t->id24 == id && t->b28)
            return 1;
    return 0;
}
