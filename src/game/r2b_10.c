/* Area r2b, file 10: cue track playback. Names inferred. */
#include "r2b.h"

int   sub_000E0EE0(int id, int group);      /* start message group, returns its handle */
void  sub_000E0EA0(int caption);

/* 0x000E2D60: find the cue at pos on track 4. Unless busy: drop a finished message; on a new
   cue pick its voice, play its hint and start its message group; with captions on (or the
   voice switch set) show the cue's caption; with no cue, reopen the box on the current voice.
   Always refresh the box. Returns the cue. o arrives in ESI and pos in EAX; written here as
   ordinary parameters. */
R2bCue *r2b_CueStep(R2bCueSet *o, uint32_t pos, R2bCue *last)
{
    R2bCue *c = (R2bCue *)r2b_TrackFind((R2bTracks *)o, 4, pos, 0);
    if (o->busy310 == 0) {
        if (o->msg31C >= 0 && sub_000482B0(o->msg31C) == 0)
            o->msg31C = -1;
        if (c != 0) {
            if (c != last) {
                if (aec_3F0A84 != 0)
                    r2b_g3F1B1C = (void *)o->voice2C8[o->voiceIdx314];
                r2b_PlayHint(c->hint04);
                if (c->group08 >= 0)
                    o->msg31C = sub_000E0EE0(o->id00, c->group08);
            }
            if (aec_413140 != 0 || aec_3F0A84 != 0) {
                sub_000E0EA0(c->caption0C);
                sub_0003FCE0(aec_3F118C);
                return c;
            }
        } else if (r2b_g3F1B1C != 0) {
            sub_0003FC10(aec_3F118C);
            sub_0003FCB0(aec_3F118C, sub_0003FA70(r2b_g3F1B1C, 0), 0, 20.0f, -1.0f);
        }
    }
    sub_0003FCE0(aec_3F118C);
    return c;
}
