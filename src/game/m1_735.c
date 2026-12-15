/* Area m1, file 735: hit test between an attacker and a target body (0x000A2630). Names inferred. */
#include <stdint.h>

typedef struct M1Sph735 { float c[4]; float r; } M1Sph735;
typedef struct M1Cap735 { float a[4]; float r10; float h14; } M1Cap735;
typedef struct M1Body735 {
    uint8_t unk000[4];
    int32_t kind04;             /* +0x004 */
    uint8_t unk008[0x60 - 8];
    float   pos60[4];           /* +0x060 */
    uint8_t unk070[0xD0 - 0x70];
    int32_t shapeD0;            /* +0x0D0 1 = mesh */
    uint8_t unk0D4[4];
    float   offD8[3];           /* +0x0D8 */
    uint8_t unk0E4[4];
    float   radE8;              /* +0x0E8 */
} M1Body735;
typedef struct M1Own735 { uint8_t unk000[0x120]; M1Body735 *body120; } M1Own735;

extern uint8_t g_stats[];                   /* 0x0041FEC0 */

void m1_TgtInfo0C4250(void *stats, M1Cap735 *cap, float *size);
void sub_000EDEC0(M1Body735 *b, M1Cap735 *cap);
void sub_0009F710(M1Body735 *b, M1Cap735 *cap);
int  sub_000EE2B0(M1Sph735 *s, M1Cap735 *c, float *hit);
void sub_000F5D40(float *dst, const float *src);
void sub_0001B4D0(M1Body735 *b, void *mesh);
int  m1_MeshSphereHit1B9E0(void *mesh, const float *c, float r, float *hit, int flags);

/* 0x000A2630: tests attacker a (kind 1 player weapon, 2/4/5 and 12
   capsules from their own builders) against o's body: a mesh body is
   tested with a's sphere (returns 0/1), a sphere body with a's capsule
   (0 for a degenerate capsule). Writes the hit point to hit. */
int m1_BodyHitA2630(M1Own735 *o, M1Body735 *a, float *hit)
{
    float size[4];
    M1Cap735 cap;
    M1Sph735 s;
    uint8_t mesh[0x94];
    volatile float rr;          /* the original also stores radius + 0.5 */
    M1Body735 *b = o->body120;
    float h;

    size[0] = 0.0f;
    size[1] = 0.0f;
    size[2] = 0.0f;
    size[3] = 1.0f;
    if (!b || !a)
        return 0;
    if (b->shapeD0 != 1) {
        sub_000F5D40(s.c, b->pos60);
        s.r = b->radE8;
        switch (a->kind04) {
        case 1:
            m1_TgtInfo0C4250(g_stats, &cap, size);
            cap.r10 = size[0];
            h = size[1];
            break;
        case 2:
        case 4:
        case 5:
            sub_000EDEC0(a, &cap);
            h = cap.h14 * -1.0f;
            break;
        case 12:
            sub_0009F710(a, &cap);
            h = cap.h14 * -1.0f;
            break;
        default:
            return 0;
        }
        cap.h14 = h;
        if (cap.r10 == 0.0f)
            return 0;
        if (h == 0.0f)
            return 0;
        return sub_000EE2B0(&s, &cap, hit);
    }
    s.c[0] = a->offD8[0] + a->pos60[0];
    s.c[1] = a->pos60[1] + a->offD8[1];
    s.c[2] = a->pos60[2] + a->offD8[2];
    s.c[3] = a->pos60[3];
    rr = a->radE8 + 0.5f;
    sub_0001B4D0(b, mesh);
    return m1_MeshSphereHit1B9E0(mesh, s.c, a->radE8, size, 0) ? 1 : 0;
}
