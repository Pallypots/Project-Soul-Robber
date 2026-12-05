/* Area m1, file 473: title screen loader (0x3C420). Names inferred. */
#include <stdint.h>
#include "m1_sprite.h"

/* One title sprite placement (0x28 bytes). */
typedef struct M1TitleSpr {
    int32_t  frame;             /* +0x00 */
    float    x, y;              /* +0x04 */
    float    sx, sy;            /* +0x0C */
    float    rot;               /* +0x14 */
    float    speed;             /* +0x18 */
    float    f80;               /* +0x1C */
    uint32_t color;             /* +0x20 */
    uint32_t flags;             /* +0x24 or-ed into the sprite flags */
} M1TitleSpr;

extern int32_t     r1d_g3DDC74;              /* loader state, 10000 = done */
extern M1Sprite   *m1_heap3DDC70;            /* 20 title sprites */
extern int32_t     r1d_tex3DDC98[7];
extern const char *m1_ttlFiles2C4620[8];     /* 7 textures, then the sprite bank */
extern M1TitleSpr  m1_ttlSpr2C4640[20];
extern uint8_t     m1_fadeBuf428F40[];
void  sub_001A1AC0(void);
char *sub_000529F0(void);
int   m1_FileBusy04F6D0(const char *name);
int   m1_FileSize04F680(const char *name);
void *a50_Alloc(int pool, int size, int a, int b);
void  r1e_MovieStartA(const char *name, void *buf);
int   sub_0004F4D0(void);
int   sub_00053CA0(int k);
void *m1_PathOp53D70(const char *name);
int   sub_00084C00(void *file, int k);
void  sub_00014DA0(void *bank);
void  a60_TimerSetCount(void *f, int n);
void  m1_FadeStart72EE0(void *f, int a, float t, int b);

/* 0x3C420: step the title loader: 0 saves temp state; 2 starts streaming the mode's intro
   file; 3 waits for it; 100 allocates the sprites; 101 waits for the files, loads seven
   textures and the sprite bank, sets up 20 sprites from the placement table, starts the
   fade and finishes. Returns 1 while not done. */
int m1_TitleLoad03C420(void) {
    int s, i;
    char *f;
    void *b;
    M1TitleSpr *r;
    M1Sprite *h;
    switch (r1d_g3DDC74) {
    case 0:
        sub_001A1AC0();
        s = 2;
        break;
    case 2:
        f = sub_000529F0() + 0xCA;
        if (!m1_FileBusy04F6D0(f))
            r1e_MovieStartA(f, a50_Alloc(1, m1_FileSize04F680(f), 0, 0));
        s = 3;
        break;
    case 3:
        if (sub_0004F4D0())
            goto keep;
        s = 100;
        break;
    case 100:
        m1_heap3DDC70 = a50_Alloc(1, 0xC30, 0, 0);
        r1d_g3DDC74 = 101;
        /* fall through */
    case 101:
        if (sub_00053CA0(1))
            goto keep;
        for (i = 0; i < 7; i++)
            r1d_tex3DDC98[i] = sub_00084C00(m1_PathOp53D70(m1_ttlFiles2C4620[i]), 0);
        b = m1_PathOp53D70(m1_ttlFiles2C4620[7]);
        sub_00014DA0(b);
        sub_00014D00(m1_heap3DDC70, b, r1d_tex3DDC98[0]);
        h = m1_heap3DDC70;
        h->tex[0] = r1d_tex3DDC98[1];
        h->tex[1] = r1d_tex3DDC98[2];
        h->tex[2] = r1d_tex3DDC98[3];
        h->tex[3] = r1d_tex3DDC98[4];
        h->tex[4] = r1d_tex3DDC98[5];
        h->tex[5] = r1d_tex3DDC98[6];
        sub_00014E30(h, 0, 0, 0, 0);
        for (i = 0; i < 20; i++) {
            r = &m1_ttlSpr2C4640[i];
            h = &m1_heap3DDC70[i];
            *h = m1_heap3DDC70[0];
            sub_000150B0(h, r->frame);
            h = &m1_heap3DDC70[i];
            h->x = r->x;
            h->y = r->y;
            h->sx = r->sx;
            h->sy = r->sy;
            h->rot = r->rot;
            h->speed = r->speed;
            h->f80 = r->f80;
            h->color = r->color;
            h->flags |= r->flags;
        }
        a60_TimerSetCount(m1_fadeBuf428F40, 0);
        m1_FadeStart72EE0(m1_fadeBuf428F40, 0, 1.0f, 0);
        s = 10000;
        break;
    default:
        goto keep;
    }
    r1d_g3DDC74 = s;
    return s != 10000;
keep:
    return r1d_g3DDC74 != 10000;
}
