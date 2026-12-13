/* Area m3: model animation play (0x000E1060). Names inferred. */
#include <stdint.h>

typedef struct M3MAnim49 { uint8_t unk00[8]; uint8_t b8; uint8_t unk09[3]; int32_t motC; int32_t parts10; uint8_t unk14[4]; int32_t blend18; } M3MAnim49;
typedef struct M3Mot49 { uint8_t unk00[8]; int32_t cur8; uint8_t unk0C[8]; void *player14; } M3Mot49;
typedef struct M3Mdl49 { uint8_t unk00[0x30]; M3Mot49 *mot30; } M3Mdl49;
M3MAnim49 *sub_00083120(M3Mot49 *m, int anim);
int  sub_00082FC0(M3MAnim49 *a, int anim);
void r4e_MotionStart(void *p, int mot, int flags, int frames);
void r4d_PartsClearMask(void *p, int m);
void r4d_PartsSetMask(void *p, int m);
void sub_001AEDD0(void *p, int parts);
void sub_00082F90(M3Mot49 *m, M3MAnim49 *a);

/* 0x000E1060: like 0xA4050 on a model directly: play animation anim
   (negative keeps the current one) over ms milliseconds (60 fps frames;
   negative = 0 frames, 0 = the animation's own length), blend flag
   4/8/16/32 from slot (1..4) or the animation, then set the part masks.
   The original builds ms*60 with imul 0x3C; modern cl uses lea/shl
   (waiver imm:0x3c, precedent a8c_FramesToSeconds, r1e_SObjOpEx); the
   ms<0 test reuses the flags with jge in the original, jns in modern cl
   (waiver jcc:s/ns, precedent m1_LoadBarE8690). */
void m3_MdlPlayE1060(M3Mdl49 *o, int anim, int ms, int slot)
{
    int t[4];
    M3Mot49 *m;
    M3MAnim49 *a;
    int f;

    t[0] = 4; t[1] = 8; t[2] = 0x10; t[3] = 0x20;
    if (o == 0)
        return;
    m = o->mot30;
    if (anim == m->cur8)
        return;
    if (anim < 0)
        anim = m->cur8;
    m->cur8 = anim;
    a = sub_00083120(m, anim);
    if (a == 0 || a->motC == 0)
        return;
    if (ms > 0)
        f = ms * 60 / 1000;
    else if (ms < 0)
        f = 0;
    else
        f = sub_00082FC0(a, m->cur8);
    r4e_MotionStart(m->player14, a->motC, t[slot ? slot - 1 : a->blend18] | 2, f);
    r4d_PartsClearMask(m->player14, 2);
    if (!(a->b8 & 1))
        r4d_PartsSetMask(m->player14, 4);
    else
        r4d_PartsClearMask(m->player14, 4);
    sub_001AEDD0(m->player14, a->parts10);
    sub_00082F90(m, a);
}
