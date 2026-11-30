/* Shared voice-slot type for area m1 (m1_voices420F20, 56 slots of 0xDC bytes at 0x420F20). */
#ifndef M1_VOICE_H
#define M1_VOICE_H
#include <stdint.h>

typedef struct M1Voice {
    uint32_t flags;         /* +0x00  0x80000000 in use, 0x40 fading in */
    int32_t  kind;          /* +0x04 */
    float    fadeTime;      /* +0x08  frames */
    float    fadeLeft;      /* +0x0C  frames */
    uint8_t  unk10[0xC0];
    int32_t  user;          /* +0xD0 */
    uint8_t  unkD4[8];
} M1Voice;

extern M1Voice m1_voices420F20[56];
int m1_VoiceStart0A88B0(int kind, const float *pos, const float *dir);

#endif
