#ifndef M1_JACK_H
#define M1_JACK_H
#include <stdint.h>
/* Pieces of Jack's character data (g_stats, 0x0041FEC0) set up by 0x000BCCA0, as
   named sub-objects so the player struct in oogie.h keeps only the fields it had. */

/* Camera follow controller (0x3C bytes), two of them at g_stats+0x44. */
typedef struct M1CamCtl {
    uint8_t  unk00[0x30];
    uint32_t flags30;          /* +0x30 */
    uint8_t  unk34[4];
    float   *lim38;            /* +0x38 swing limit set */
} M1CamCtl;
extern M1CamCtl m1_jackCams41FF04[2];        /* 0x0041FF04 */
extern float   *const m1_camSets2E68A0[2];   /* 0x002E68A0 initial limit sets */
extern float    m1_camLim2E6850[16];         /* 0x002E6850 */
extern int32_t  m1_gameMode41FF94;           /* 0x0041FF94 */
extern int32_t  m1_jackModes41FF98[2];       /* 0x0041FF98 (g_stats+0xD8) */
extern int32_t  m1_jackState420078[2];       /* 0x00420078 (g_stats+0x1B8) */
extern uint32_t m1_jackFlags420010;          /* 0x00420010 (g_stats+0x150) */

/* Jack's model node (fields used by 0x000BCCA0). */
typedef struct M1JackPart {
    uint8_t  unk00[0x80];
    struct M1JackPart *next80; /* +0x80 */
    uint8_t  unk84[8];
    int32_t  kind8C;           /* +0x8C */
    uint8_t  unk90[0xC4 - 0x90];
    struct M1JackBody *bodyC4; /* +0xC4 */
} M1JackPart;
typedef struct M1JackBody { uint8_t unk000[0x7F0]; uint8_t bones7F0[0x10]; } M1JackBody;
typedef struct M1JackNode {
    uint8_t  unk000[0x0C];
    uint32_t flags0C;          /* +0x00C */
    uint8_t  unk010[0x10];
    M1JackPart *part20;        /* +0x020 */
    uint8_t  unk024[0xD0 - 0x24];
    int32_t  iD0;              /* +0x0D0 */
    uint8_t  unk0D4[0xF0 - 0xD4];
    int32_t  iF0, iF4;         /* +0x0F0 */
    uint8_t  unk0F8[0x11C - 0xF8];
    int32_t  i11C, i120;       /* +0x11C */
} M1JackNode;

/* Resource block at g_stats+0xFD0 (0x00420E90). */
typedef struct M1JackRes {
    void       *a00, *b04;
    M1JackNode *node08;        /* +0x08 (0x00420E98 g_playerObj) */
    int32_t     i0C;
    uint8_t     unk10[0x30 - 0x10];
    int32_t     cap30, n34, i38, i3C;   /* +0x30 */
    int32_t    *buf40;         /* +0x40 5 ints */
    uint8_t     unk44[0x50 - 0x44];
    int32_t     cap50, n54, i58, i5C;   /* +0x50 */
    int32_t    *buf60;         /* +0x60 0x3C ints */
} M1JackRes;
extern M1JackRes m1_jackRes420E90;           /* 0x00420E90 */

void *sub_00053AB0(int size, const void *a, int line);
void  r1e_TrailInit(M1CamCtl *c, M1JackPart *part, float *lim);   /* 0x0003C250 */
void  m1_BoneEntsInitCE880(void);
void  sub_000CEF60(void);
void  sub_000D3260(void *stats);
void  sub_000CF6E0(void *stats);
void  aab_Show1B3A0(void *node);
void  sub_000CA400(void *stats);
void  sub_000CA200(void *bones, float *a, float *b, float sgn, float x, float y);
void  m1_JackInit0BCCA0(void *a, void *b, M1JackNode *node);       /* 0x000BCCA0 */
#endif
