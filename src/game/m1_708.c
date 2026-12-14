/* Area m1, file 708: pick a respawn point (0x001374E0). Names inferred. */
#include <stdint.h>

typedef struct M1Spawn708 { float pt[3][4]; uint8_t unk30[8]; } M1Spawn708;   /* 0x38 bytes */
typedef struct M1Rig708 { uint8_t unk000[0x17C]; int32_t area17C; } M1Rig708;
typedef struct M1Obj708 { uint8_t unk000[0x278]; M1Rig708 *rig278; } M1Obj708;

extern M1Spawn708 m1_spawns31C888[3];
void sub_000F5D40(void *dst, const void *src);
void sub_000F5D40b(void *dst, const void *src);   /* aliases of 0x0F5D40 keep the four */
void sub_000F5D40c(void *dst, const void *src);   /* fixed-point copies apart */
void sub_000F5D40d(void *dst, const void *src);
int  sub_001C7EE1(void);                  /* rand */
int  r2d_PosIsClear(float *pos);          /* regargs: pos=ESI */

/* 0x1374E0: set pos to a respawn point for o: areas 0x11..0x14 have one fixed
   point each; lower areas try up to four random entries (one of three spots,
   one of two points) until the spot is clear. Inputs pos in ECX, o in EAX;
   written as ordinary parameters. Returns 1, or the last clear test. */
#pragma optimize("s", on)   /* imul by 0x38 like the original */
int m1_SpawnPick1374E0(float *pos, M1Obj708 *o)
{
    float p14[4] = { 265.81f, -22.5f, 155.16f, 1.0f };
    float p13[4] = { 244.11f, -11.34f, 202.61f, 1.0f };
    float p12[4] = { 252.25f, -32.8f, 178.6f, 1.0f };
    float p11[4] = { 228.87f, -8.83f, 158.69f, 1.0f };
    int k = o->rig278->area17C;
    int i, r, s;

    if (k > 0x10) {
        if (k == 0x14) {
            sub_000F5D40(pos, p14);
            return 1;
        }
        if (k == 0x13) {
            sub_000F5D40b(pos, p13);
            return 1;
        }
        if (k == 0x12) {
            sub_000F5D40c(pos, p12);
            return 1;
        }
        if (k == 0x11)
            sub_000F5D40d(pos, p11);
        return 1;
    }
    for (i = 0; i < 4; i++) {
        r = sub_001C7EE1() % 3;
        s = sub_001C7EE1() % 2;
        sub_000F5D40(pos, m1_spawns31C888[r].pt[s]);
        k = r2d_PosIsClear(pos);
        if (k == 1)
            break;
    }
    return k;
}
#pragma optimize("", on)
