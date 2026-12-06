/* Area m1, file 607: room entry placement (0x000A2FB0). Names inferred. */
#include <stdint.h>

typedef struct M1Kind607 {
    uint8_t unk00[8];
    int32_t kind08;
} M1Kind607;

typedef struct M1Room607 {
    uint32_t   flags00;
    uint8_t    unk04[0x120 - 4];
    M1Kind607 *kind120;        /* +0x120 */
} M1Room607;

typedef struct M1Mark607 {
    uint8_t unk00[4];
    int32_t mode04;            /* 1: the player */
    uint8_t unk08[0x60 - 8];
    float   pos60[4];
} M1Mark607;

extern uint8_t m1_stats41FEC0[];                      /* 0x0041FEC0 player stats */
void sub_000A21C0(M1Room607 *r, void *out);
void sub_000F5D40(void *d, const void *s);            /* 16-byte copy */
void sub_000D1CA0(void *p, const float *pos);         /* place the player */
void sub_001ADBA0(float *out, const float *in, float s);
void sub_001ADBA0b(float *out, const float *in, float s);   /* alias: keeps the twin branches apart */
void sub_001AD7E0(float *d, const float *s);          /* normalise */
void sub_001ADAF0(float *d, const float *a, const float *b);
void sub_000CF330(void *p, const float *pos, float s);

/* 0x000A2FB0: place mark m at the room's entry point (the player through
   0x000D1CA0) when the room has flag 0x100000; with flag 0x200000 face it
   along a direction picked by the room kind (0x26: entry +0x40, 0x48:
   entry +0x60, otherwise the reverse of m's position), flattened and
   normalised, and for the player aim at the point 100 units ahead. */
void m1_RoomPlace0A2FB0(M1Room607 *r, M1Mark607 *m)
{
    uint8_t *e;
    float dir[4], pos[4], ahead[4];
    sub_000A21C0(r, &e);
    sub_000F5D40(pos, e + 0x70);
    if (r->flags00 & 0x100000) {
        if (m->mode04 == 1)
            sub_000D1CA0(m1_stats41FEC0, pos);
        else
            sub_000F5D40(m->pos60, pos);
    }
    if (!(r->flags00 & 0x200000))
        return;
    switch (r->kind120->kind08) {
    case 0x26:
        sub_000F5D40(dir, e + 0x40);
        break;
    case 0x48:
        sub_000F5D40(dir, e + 0x60);
        break;
    case 0x8B:
        sub_001ADBA0b(dir, m->pos60, -1.0f);
        break;
    default:
        sub_001ADBA0(dir, m->pos60, -1.0f);
        break;
    }
    dir[1] = 0.0f;
    sub_001AD7E0(dir, dir);
    if (m->mode04 == 1) {
        sub_001ADBA0(ahead, dir, 100.0f);
        sub_001ADAF0(pos, pos, ahead);
        sub_000CF330(m1_stats41FEC0, pos, 1.0f);
    }
}
