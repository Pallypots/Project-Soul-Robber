/* Area m1, /GS file 20: stage loading job (0x000550F0). Names inferred. */
#include <stdint.h>
#include "m1_sprite.h"

void __stosd(unsigned long *d, unsigned long v, unsigned int n);
#pragma intrinsic(__stosd)

extern int32_t      m1_g3E3940;             /* 0x003E3940 loader step */
extern int32_t      a5b_g3E3944;            /* 0x003E3944 boot mode (0 disc, 1, 2) */
extern uint8_t     *m1_save3E3934;          /* 0x003E3934 work block (0x123120 bytes) */
extern int32_t      m1_mode3E3950;          /* 0x003E3950 start of the cleared state block */
extern int32_t      m1_io3E3954;            /* 0x003E3954 */
extern int32_t      m1_handles3E3914[7];    /* 0x003E3914 texture handles, [6] room */
extern int32_t      m1_handle3E3948;        /* 0x003E3948 */
extern int32_t      m1_roomStep3E394C;      /* 0x003E394C */
extern int32_t      m1_saveStep3E3930;      /* 0x003E3930 */
extern int32_t      m1_saveSlot3E3960;      /* 0x003E3960 */
extern int32_t      m1_roomSlot3E398C;      /* 0x003E398C */
extern int32_t      m1_menuHint3E3998;      /* 0x003E3998 */
extern int32_t      m1_state3E3F44;         /* 0x003E3F44 */
extern M1Sprite     m1_spr3E39C8[9];        /* 0x003E39C8 menu sprites */
extern const char  *m1_saveName2DCDD8[0x12]; /* 0x002DCDD8 resource names */
extern const char   m1_fmtSave26C254[];     /* "host0:data/2d/save/%s" */
extern const char   m1_fmtBms267718[];      /* "%s%s.bms" */
extern const char   m1_strU2DCE20[], m1_strSys2DCE2C[], m1_strImg2DCE38[];
extern uint8_t      m1_fadeBuf428F40[];     /* 0x00428F40 */
extern int32_t      a60_v428F20;            /* 0x00428F20 */

void  sub_000325A0(int a);
void  sub_001A1AC0(void);
void  sub_000580D0(void);                   /* yield to the main loop */
int   sub_00031C50(void);
int   sub_00031560(int a, int b);
int   sub_0004F6D0(int id);                 /* file still busy */
int   sub_0004F6B0(int id);                 /* file size */
void *sub_00053820(int pool, int size, void *a, int b);
int   sub_0004FAE0(int id, void *buf);
int   sub_0004F4D0(void);                   /* nonzero while loading */
int   sub_000529F0(void);
int   sub_0004F680(int id);
int   sub_0004FA70(int id, void *buf);
void  sub_0004F700(int id);
void  aac_SetTriple(int a, int b, int c);
void  aac_SetPath40C040(const char *s);
void  aac_SetStr40C044(const char *s);
void  aac_SetStr40C02C(const char *s);
void  m1_SaveDefaults054FE0(void);
void  sub_00053E20(const char *name, void *dst);
void  sub_00053ED0(const char *name, void *dst);
int   sub_0007E0A0(char *buf, const char *fmt, ...);
const char *sub_00052A10(void);             /* language suffix */
int   sub_0007E070(char *buf, int size, const char *fmt, ...);
int   sub_00053CA0(int a);
void  sub_0004F720(void);
void  sub_00102FA0(void);
void  sub_00075F00(void *t);
void  sub_0003FAB0(void *anim, void *owner);
void  sub_00018620(void *anim, int id);
void  sub_00076060(void *h);
void *sub_0003FA70(void *a, int b);
void  sub_0003FCB0(void *t, void *a, int b, float c, float d);
int   sub_00084C00(const void *p, int a);
void  sub_00014DA0(void *p);
void  sub_0002BAB0(void);
void  sub_00014E80(M1Sprite *s);
void  a60_TimerSetCount(void *o, int n);
void  sub_00072EE0(void *o, int a, float t, int b);
int   sub_001A1060(void *target, int ev);
void  sub_00058190(void);

#define W(o)        (m1_save3E3934 + (o))
#define LOAD_FILE(id, next)                                                     \
    if (sub_0004F6D0(id) == 0)                                                  \
        sub_0004FAE0(id, sub_00053820(1, sub_0004F6B0(id), 0, 0));              \
    m1_g3E3940 = (next)
#define WAIT_FILE(next)                                                         \
    if (sub_0004F4D0() == 0)                                                    \
        m1_g3E3940 = (next)
#define LANG_BMS(i, off)                                                        \
    sub_0007E070(buf, 0x7F, m1_fmtBms267718, m1_saveName2DCDD8[i], sub_00052A10()); \
    sub_00053E20(buf, W(off))
#define TEXT_SET(k, id)                                                         \
    sub_00018620(W(0x122A20 + (k) * 0x20), id);                                 \
    sub_00076060(*(void **)W(0x122A28 + (k) * 0x20));                           \
    sub_0003FCB0(W(0x122A20 + (k) * 0x20),                                      \
                 sub_0003FA70(*(void **)W(0x122AA0 + (k) * 4), 0), 0, 0.0f, -1.0f)

/* 0x000550F0: the stage loading job; runs forever, yielding (0x580D0) after
   every step. 0-1: save the temp state; 2: wait for 0x31C50; 3-10: load
   files 0xB8, 0xBA, the movie for the video mode (0xA8 + mode) and 0xA7
   one by one; 100: allocate the work block, clear the state block, set the
   save paths and load the menu images (from host0 in mode 0, from the disc
   in mode 1, nothing in mode 2) and the language .bms texts; 101: when the
   queue is empty set up the four text boxes, texture handles and the menu
   sprites, reset the menu state, start a fade and signal `owner` (event 1). */
void m1_LoadJob550F0(void *owner)
{
    char buf[0x80];
    char path[0x40];
    int i, o, n, k;
    M1Sprite *s;

    for (;;) {
        switch (m1_g3E3940) {
        case 0:
            if (a5b_g3E3944 != 2)
                sub_000325A0(1);
            sub_001A1AC0();
            m1_g3E3940 = 2;
            break;
        case 2:
            if (sub_00031C50() == 0)
                sub_00031560(0, 0);
            else
                m1_g3E3940 = 3;
            break;
        case 3:
            LOAD_FILE(0xB8, 4);
            break;
        case 4:
            WAIT_FILE(5);
            break;
        case 5:
            LOAD_FILE(0xBA, 6);
            break;
        case 6:
            WAIT_FILE(7);
            break;
        case 7:
            if (a5b_g3E3944 != 2) {
                i = sub_000529F0() + 0xA8;
                if (sub_0004F6D0(i) == 0)
                    sub_0004FA70(i, sub_00053820(5, sub_0004F680(i), 0, 0));
            }
            m1_g3E3940 = 8;
            break;
        case 8:
            WAIT_FILE(9);
            break;
        case 9:
            LOAD_FILE(0xA7, 10);
            break;
        case 10:
            WAIT_FILE(100);
            break;
        case 100:
            m1_save3E3934 = sub_00053820(1, 0x123120, 0, 0);
            __stosd((unsigned long *)&m1_mode3E3950, 0, 0x17D);
            sub_0004F700(0xB8);
            aac_SetTriple(0x200, 0x80, 0x800);
            aac_SetPath40C040(m1_strU2DCE20);
            aac_SetStr40C044(m1_strSys2DCE2C);
            aac_SetStr40C02C(m1_strImg2DCE38);
            m1_SaveDefaults054FE0();
            switch (a5b_g3E3944) {
            case 0:
                m1_mode3E3950 = 0;
                m1_io3E3954 = 0;
                sub_0007E0A0(path, m1_fmtSave26C254, m1_saveName2DCDD8[0]);
                sub_00053E20(path, W(0x2C900));
                sub_00053E20(m1_saveName2DCDD8[3], W(0x8C900));
                sub_00053ED0(m1_saveName2DCDD8[4], W(0xCC980));
                sub_00053ED0(m1_saveName2DCDD8[5], W(0xECA00));
                sub_00053ED0(m1_saveName2DCDD8[6], W(0xF0A80));
                sub_00053ED0(m1_saveName2DCDD8[7], W(0x100B00));
                sub_00053ED0(m1_saveName2DCDD8[8], W(0x110B80));
                sub_00053ED0(m1_saveName2DCDD8[10], W(0x118C00));
                sub_00053E20(m1_saveName2DCDD8[11], W(0x11CC00));
                sub_00053E20(m1_saveName2DCDD8[12], W(0x11DC00));
                sub_00053ED0(m1_saveName2DCDD8[13], W(0x11E480));
                break;
            case 1:
                m1_mode3E3950 = 1;
                m1_io3E3954 = 0;
                sub_00053E20(m1_saveName2DCDD8[3], W(0x8C900));
                sub_00053ED0(m1_saveName2DCDD8[4], W(0xCC980));
                sub_00053ED0(m1_saveName2DCDD8[6], W(0xF0A80));
                sub_00053ED0(m1_saveName2DCDD8[7], W(0x100B00));
                sub_00053ED0(m1_saveName2DCDD8[8], W(0x110B80));
                sub_00053ED0(m1_saveName2DCDD8[9], W(0xECA00));
                sub_00053ED0(m1_saveName2DCDD8[10], W(0x118C00));
                sub_00053E20(m1_saveName2DCDD8[11], W(0x11CC00));
                sub_00053ED0(m1_saveName2DCDD8[12], W(0x11DC00));
                sub_00053ED0(m1_saveName2DCDD8[13], W(0x11E480));
                break;
            case 2:
                m1_mode3E3950 = 2;
                m1_io3E3954 = 0;
                break;
            }
            LANG_BMS(14, 0x20900);
            if (a5b_g3E3944 != 2) {
                LANG_BMS(15, 0x23900);
                LANG_BMS(16, 0x26900);
                LANG_BMS(17, 0x29900);
            }
            m1_g3E3940 = 0x65;
            /* fall through */
        case 101:
            if (sub_00053CA0(1) != 0)
                break;
            sub_0004F720();
            sub_00102FA0();
            for (i = 0, o = 0x122A20; o < 0x122AA0; o += 0x20, i += 0x968) {
                sub_00075F00(W(i + 0x120480));
                sub_0003FAB0(W(o), W(i + 0x120480));
            }
            *(uint8_t **)W(0x122AA0) = W(0x20900);
            if (a5b_g3E3944 != 2) {
                *(uint8_t **)W(0x122AA4) = W(0x23900);
                *(uint8_t **)W(0x122AA8) = W(0x26900);
                *(uint8_t **)W(0x122AAC) = W(0x29900);
                TEXT_SET(0, 0xA);
                TEXT_SET(1, 0xB);
                TEXT_SET(2, 0xC);
                TEXT_SET(3, 0xA);
                m1_handles3E3914[0] = sub_00084C00(W(0x8C900), 0);
                m1_handles3E3914[1] = sub_00084C00(W(0xCC980), 0);
                m1_handles3E3914[2] = sub_00084C00(W(0xECA00), 0);
                m1_handles3E3914[3] = sub_00084C00(W(0xF0A80), 0);
                m1_handles3E3914[4] = sub_00084C00(W(0x100B00), 0);
                m1_handles3E3914[5] = sub_00084C00(W(0x110B80), 0);
                m1_handles3E3914[6] = -1;
                m1_handle3E3948 = sub_00084C00(W(0x11DC00), 0);
                sub_00014DA0(W(0x118C00));
                sub_00014DA0(W(0x11CC00));
                sub_00014DA0(W(0x11E480));
                sub_00014D00(&m1_spr3E39C8[0], W(0x118C00), m1_handles3E3914[2]);
                m1_spr3E39C8[0].tex[0] = m1_handles3E3914[3];
                m1_spr3E39C8[0].tex[1] = m1_handles3E3914[4];
                m1_spr3E39C8[0].tex[2] = m1_handles3E3914[5];
                sub_00014E30(&m1_spr3E39C8[0], 0, 0, 0, 0);
                m1_spr3E39C8[1] = m1_spr3E39C8[0];
                m1_spr3E39C8[2] = m1_spr3E39C8[0];
                sub_00014D00(&m1_spr3E39C8[3], W(0x11CC00), m1_handles3E3914[1]);
                sub_00014E30(&m1_spr3E39C8[3], 0, 0, 0, 0);
                sub_0002BAB0();
                sub_00014D00(&m1_spr3E39C8[4], W(0x11E480), m1_handle3E3948);
                m1_spr3E39C8[4].tex[0] = m1_handle3E3948;
                sub_00014E30(&m1_spr3E39C8[4], 2, 0, 0, 0);
                if (sub_000529F0() == 0) {
                    m1_spr3E39C8[4].sx = 1.2f;
                    m1_spr3E39C8[4].sy = 1.2f;
                } else {
                    m1_spr3E39C8[4].sx = 1.1f;
                    m1_spr3E39C8[4].sy = 1.0f;
                }
                m1_spr3E39C8[4].color = 0x80808080;
                for (s = &m1_spr3E39C8[4], k = 0; (int)s < (int)&m1_spr3E39C8[9]; s++, k += 0x32) {
                    *s = m1_spr3E39C8[4];
                    for (n = k; n > 0; n--)
                        sub_00014E80(s);
                }
                n = -1;
                m1_menuHint3E3998 = n;
                sub_000325A0(0);
            } else {
                TEXT_SET(0, 0xD);
                n = -1;
            }
            m1_roomStep3E394C = 0;
            m1_state3E3F44 = 0;
            m1_saveStep3E3930 = 0;
            m1_saveSlot3E3960 = n;
            m1_roomSlot3E398C = n;
            a60_TimerSetCount(m1_fadeBuf428F40, 0);
            sub_00072EE0(m1_fadeBuf428F40, 0, 8.0f, 0);
            a60_v428F20 = 0;
            m1_g3E3940 = 0x2710;
            sub_001A1060(owner, 1);
            sub_00058190();
            break;
        }
        sub_000580D0();
    }
}
