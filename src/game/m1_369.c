/* Area m1, file 369: voice starters. Names inferred. */
#include <stdint.h>
#include "m1_voice.h"

/* 0xA8510 takes the voice in edi and the parameter in edx; written as ordinary parameters. */
void sub_000A8510(M1Voice *v, int param);

/* 0xA9440: start a voice at a position, tag it with a user value, set its parameter and,
   when a fade-in time in seconds is given, fade it in over that many frames (60 per second). */
int m1_VoiceStartFade0A9440(int kind, int param, int user, const float *pos, const float *dir, float fadeSecs) {
    M1Voice *v;
    int i = m1_VoiceStart0A88B0(kind, pos, dir);
    if (i < 0) return -1;
    v = &m1_voices420F20[i];
    v->user = user;
    sub_000A8510(v, param);
    if (fadeSecs > 0.0f) {
        fadeSecs *= 60.0f;
        v->flags |= 0x40;
        v->fadeTime = fadeSecs;
        v->fadeLeft = fadeSecs;
    }
    return i;
}
