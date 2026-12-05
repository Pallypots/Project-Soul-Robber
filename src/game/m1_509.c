/* Area m1, group 509: helper range check (0x000FD5F0). Names inferred. */
#include <stdint.h>

typedef struct M1Mdl509 { uint8_t unk00[0x60]; float pos60[4]; } M1Mdl509;
typedef struct M1Hp509 {
    uint8_t   unk00[0x6C];
    int32_t   mode6C;         /* +0x6C */
    uint8_t   unk70[0x8C - 0x70];
    M1Mdl509 *m8C;            /* +0x8C helper model */
    uint8_t   unk90[0xA8 - 0x90];
    float     rateA8;         /* +0xA8 frame step */
    uint8_t   unkAC[0xF0 - 0xAC];
    float     coolF0;         /* +0xF0 cooldown */
    uint8_t   unkF4[4];
    int32_t   busyF8;         /* +0xF8 */
} M1Hp509;

extern M1Hp509  *m1_helper3F611C;    /* 0x003F611C */
extern M1Mdl509 *g_playerObj;        /* 0x00420E98 */
int32_t sub_000F3B50(void *m);
float   r4_DistanceXZ(const float *a, const float *b);
float   sub_000FB4A0(const float *p);   /* distance to the reference point */
void    sub_000FC6F0(int32_t k);         /* regargs: k=EAX */
void    sub_000F3D10(void *m, M1Hp509 *h, int32_t st);

/* 0x000FD5F0: while the helper model is in state 2, keep it in range of
   Jack: over 95 away (and idle, cooled down, not in mode 6) move 6; else
   state 5 if over 90 from the reference, state 4 under 37, move 3 over 43. */
void m1_HelperRangeFD5F0(void)
{
    M1Hp509 *h = m1_helper3F611C;
    int32_t mode = h->mode6C;
    M1Mdl509 *m = h->m8C;
    float d;
    if (sub_000F3B50(m) != 2) return;
    d = r4_DistanceXZ(m->pos60, g_playerObj->pos60);
    if (h->coolF0 > 0.0f) h->coolF0 = h->coolF0 - h->rateA8;
    if (d > 95.0f) {
        if (h->busyF8 == 0 && mode != 6 && 0.0f >= h->coolF0)
            sub_000FC6F0(6);
        return;
    }
    if (sub_000FB4A0(m1_helper3F611C->m8C->pos60) > 90.0f) {
        sub_000F3D10(m1_helper3F611C->m8C, m1_helper3F611C, 5);
        return;
    }
    if (37.0f > d) {
        sub_000F3D10(m1_helper3F611C->m8C, m1_helper3F611C, 4);
        return;
    }
    if (d > 43.0f) sub_000FC6F0(3);
}
