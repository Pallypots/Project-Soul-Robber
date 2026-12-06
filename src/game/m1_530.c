/* Area m1, file 530: option menu backdrop and rows (register-argument callers per docs/verification.md). Names
   inferred. */
#include <stdint.h>

typedef struct M1Spr530 { float x, y; uint8_t unk08[0x84]; uint32_t col8C; uint8_t unk90[0xC]; } M1Spr530;  /* 0x9C */
typedef struct M1Quad530 { float a[4]; float b[4]; uint32_t col[4]; int32_t tex30; int32_t z34; } M1Quad530;
typedef struct M1Pkt530 { uint8_t unk00[6]; uint16_t w06; } M1Pkt530;
typedef struct M1Layer530 { uint8_t unk00[8]; M1Pkt530 *pkt08; } M1Layer530;

extern int32_t a60_v3E7508, a60_v3E7538;
extern uint32_t a60_v3E750C;
extern M1Spr530 m1_optRowsA3E7864[3], a60_buf3E75F4[3], m1_optCursor3E7558;
extern uint8_t m1_optFade3E753D;
extern M1Layer530 m1_optLayer3E7370;
void *sub_000720D0(void *p, float x, float y, float w, float h, int col, int a, int b, int c, int d);
void *sub_00072420(void *dl, M1Quad530 *q);
int   sub_000529F0(void);
void  sub_000150B0(M1Spr530 *s, int32_t k);
void *sub_00017AE0(void *dl, M1Spr530 *s);
void  sub_00014E80(M1Spr530 *s);
void *sub_0003FBD0(void *dl, void *layer);

/* 0x00077AA0: option menu: dark full-screen box when inactive (state 1), else the backdrop quad (texture
   0x3E7538, box if none); in state 0 the rows of page 0x12 / 0x11 or the cursor of page 0x10 placed by video
   mode, the frame from page 2 on, and a 0x50 shade with layer 0x3E7370 on pages 0x30/0x32/0x33.
   regargs: dl=EAX. */
void *m1_OptMenu77AA0(void *dl)
{
    M1Quad530 q;
    float *py;
    M1Spr530 *s;
    int i;
    if (a60_v3E7508 == 1)
        return sub_000720D0(dl, -264.0f, -232.0f, 528.0f, 464.0f, 0, 0x80000000, 0x80000000, 0x80000000,
                            0x80000000);
    if (a60_v3E7538 != -1) {
        q.tex30 = a60_v3E7538;
        q.z34 = 0;
        q.a[0] = 0.0f;
        q.a[2] = 512.0f;
        q.a[1] = 0.0f;
        q.a[3] = 448.0f;
        q.b[0] = 0.0f;
        q.b[1] = 0.0f;
        q.b[2] = 512.0f;
        q.b[3] = 448.0f;
        q.col[3] = 0x80808080;
        q.col[2] = 0x80808080;
        q.col[1] = 0x80808080;
        q.col[0] = 0x80808080;
        dl = sub_00072420(dl, &q);
    } else {
        dl = sub_000720D0(dl, -264.0f, -232.0f, 528.0f, 464.0f, 0, 0x80000000, 0x80000000, 0x80000000,
                          0x80000000);
    }
    if (a60_v3E7508 != 0)
        return dl;
    switch (a60_v3E750C) {
    case 0x12:
        for (i = 0, py = &m1_optRowsA3E7864[0].y; (int)py < (int)&m1_optRowsA3E7864[3].y; py += 0x9C / 4, i++) {
            s = (M1Spr530 *)(py - 1);   /* the original walks a pointer at the row's y */
            s->x = 0.0f;
            switch (sub_000529F0()) {
            case 0: case 1: case 2: *py = (float)i * 26.0f + 112.0f; break;
            case 3: *py = (float)i * 29.0f + 98.0f; break;
            case 4: case 5: *py = (float)i * 29.0f + 99.0f; break;
            case 6: *py = (float)i * 31.0f + 85.0f; break;
            }
            dl = sub_00017AE0(dl, s);
            sub_00014E80(s);
        }
        break;
    case 0x11:
        for (i = 0, py = &a60_buf3E75F4[0].y; (int)py < (int)&a60_buf3E75F4[3].y; py += 0x9C / 4, i++) {
            s = (M1Spr530 *)(py - 1);
            s->x = 0.0f;
            switch (sub_000529F0()) {
            case 0: case 1: case 2: *py = (float)i * 26.0f + 112.0f; break;
            case 3: *py = (float)i * 29.0f + 98.0f; break;
            case 4: case 5: *py = (float)i * 29.0f + 99.0f; break;
            case 6: *py = (float)i * 31.0f + 85.0f; break;
            }
            dl = sub_00017AE0(dl, s);
            sub_00014E80(s);
        }
        break;
    case 0x10:
        m1_optCursor3E7558.x = 0.0f;
        switch (sub_000529F0()) {
        case 0: case 1: case 2: m1_optCursor3E7558.y = 138.0f; break;
        case 3: m1_optCursor3E7558.y = 125.0f; break;
        case 4: case 5: m1_optCursor3E7558.y = 128.0f; break;
        case 6: m1_optCursor3E7558.y = 116.0f; break;
        }
        m1_optCursor3E7558.col8C = (m1_optFade3E753D << 24) + 0x5A6464;
        sub_000150B0(&m1_optCursor3E7558, 0);
        dl = sub_00017AE0(dl, &m1_optCursor3E7558);
        break;
    }
    if (a60_v3E750C >= 2) {
        m1_optCursor3E7558.x = 0.0f;
        m1_optCursor3E7558.y = 0.0f;
        m1_optCursor3E7558.col8C = 0x80808080;
        sub_000150B0(&m1_optCursor3E7558, 1);
        dl = sub_00017AE0(dl, &m1_optCursor3E7558);
    }
    if (a60_v3E750C == 0x30 || a60_v3E750C == 0x32 || a60_v3E750C == 0x33) {
        dl = sub_000720D0(dl, -264.0f, -232.0f, 528.0f, 464.0f, 0, 0x50000000, 0x50000000, 0x50000000,
                          0x50000000);
        m1_optLayer3E7370.pkt08->w06 = 0x74;
        dl = sub_0003FBD0(dl, &m1_optLayer3E7370);
    }
    return dl;
}
