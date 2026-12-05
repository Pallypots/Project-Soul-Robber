/* Area r4i, file 13: music cue setup (0x001AC9C0). Names inferred. */
#include "r4i.h"

/* 0x001AC9C0: pick the sound bank from the global sound number, find the music track
   with this id and fill part `part` of its cue record; the last part sets the loop
   flag. Starts the cue at once unless the driver is busy. */
void r4i_CueSet(int snd, int track, int part, int count, int arg, int time, int loop)
{
    int i;
    R4fMusTrack *t;
    if (snd >= 0 && snd < 0x3A) {
        r4i_drvMode40E348 = 0;
    } else if (snd >= 0x30 && snd < 0x215) {
        snd -= 0x30;
        r4i_drvMode40E348 = 1;
    } else if (snd >= 0x215) {
        r4i_drvMode40E348 = 2;
        snd -= 0x215;
    }
    for (i = 0, t = r4f_mus40E358; i < 4; i++, t++)
        if (track == t->id24)
            break;
    if (i == 4)
        return;
    if (r4i_recs40C880[i].loop10 == 1)
        return;
    r4i_recs40C880[i].f04 = t->mode04;
    r4i_recs40C880[i].f08 = t->id24;
    r4i_recs40C880[i].count14 = count;
    r4i_recs40C880[i].f00 = snd;
    r4i_recs40C880[i].part1C[part].val = (&t->f14)[part];
    r4i_recs40C880[i].part1C[part].arg = arg;
    r4i_recs40C880[i].len0C = time / r4i_refreshHz365168;
    r4i_recs40C880[i].active18 = 1;
    if (part == count - 1)
        r4i_recs40C880[i].loop10 = loop != 0;
    if (!sub_00199810())
        sub_001AC3E0(snd, part, 0, track);
}
