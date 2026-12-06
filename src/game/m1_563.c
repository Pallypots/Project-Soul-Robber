/* Area m1, file 563: spawn a group by remaining count (0x00137690). Names inferred. */
#include <stdint.h>
#include <xmmintrin.h>

typedef struct M1Pool563 {
    uint8_t  unk000[8];
    uint8_t  flags08;            /* +0x008 bit 0: counted */
    uint8_t  unk009[0x17C - 9];
    int32_t  left17C;            /* +0x17C spawns left */
} M1Pool563;
typedef struct M1Src563 { uint8_t unk000[0x278]; M1Pool563 *pool278; } M1Src563;
typedef struct M1Pl563 { uint8_t unk00[0x60]; float pos60[4]; } M1Pl563;

extern M1Pl563 *g_playerObj;
int   sub_00135E10(void);
int   sub_001374E0(M1Src563 *o, float *pos);         /* regargs: o=EAX pos=ECX */
void  sub_001AD9F0(float *d, const float *a, const float *b);     /* d = a - b */
float sub_00145B60(float *v);                          /* heading of v */
void *sub_000ED630(int a, int b, float *pos, float *rot, int c);
void  sub_000EDF30(void *h, int32_t i, int32_t id);
void  sub_000EDF90(void *h);

/* 0x00137690: unless the pool is empty or four groups are up, pick a group
   by how many spawns are left (big groups while many remain), find a spot
   near o, face it toward the player and spawn it; a counted pool loses one.
   Returns 1 on spawn, else 0; hangs if the spawn fails. */
int sub_00137690(int unused, M1Src563 *o)
{
    M1Pool563 *s = o->pool278;
    float rot[4];
    float pos[4];
    float d[4];
    int kind, n, a, b;
    void *h;

    if ((s->flags08 & 1) && s->left17C <= 0)
        return 0;
    if (sub_00135E10() >= 4)
        return 0;
    if (s->left17C > 16) {
        kind = 5; n = 12; a = 0; b = 1;
    } else if (s->left17C > 7) {
        kind = 5; n = 9; a = 0; b = 1;
    } else if (s->left17C > 4) {
        kind = 5; a = 2; b = 1; n = 10;
    } else {
        b = 3; a = 3; kind = 15;
        n = s->left17C > 2 ? 9 : 10;
    }
    if (!sub_001374E0(o, pos))
        return 0;
    pos[1] = pos[1] - 15.0f;
    rot[0] = 0.0f;
    rot[1] = 0.0f;
    rot[2] = 0.0f;
    rot[3] = 1.0f;
    sub_001AD9F0(d, pos, g_playerObj->pos60);
    rot[1] = sub_00145B60(d);
    h = sub_000ED630(2, kind, pos, rot, n);
    if (!h)
        for (;;);
    if (s->flags08 & 1)
        s->left17C--;
    sub_000EDF30(h, 0, a);
    sub_000EDF30(h, 1, b);
    sub_000EDF90(h);
    return 1;
}
