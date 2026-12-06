/* Area r1h, /GS group 2: 2D data loading steps (0x00059D50). Names inferred. */
#include "r1h.h"

extern int32_t  r1h_step3E4B1C;           /* 0x003E4B1C loading step, 10000 = done */
extern int32_t  r1h_textOn3E4750;         /* 0x003E4750 language text loaded */
extern int32_t  r1h_fieldFade3E4770;      /* 0x003E4770 */
extern int32_t  r1h_tex3E4B28[2];         /* 0x003E4B28 */
extern const char *r1h_files2DD184[13];   /* 0x002DD184 file names; [3..5] take the language */
extern uint8_t  r1h_fade428F40[];         /* 0x00428F40 fade object */
int   r1h_GetLang1A87D0(void);
void  r1e_SpreadInit(void);
int   sub_0004F6B0(int id);
void  sub_00053E20(const char *name, void *dst);
void  sub_00072EB0(void *f, int a);
void  sub_00072EE0(void *f, int a, float b, int c);
int   sub_00079460(void);

/* 0x00059D50: run one step of the 2D data loading: steps 2/4 request files 0xD1 and 0xA0
   (unless already loaded), 3/5 wait for them; step 100 allocates the 2D data file, loads its
   parts and the language texts (language 1..5 -> text set 0, 1, 3, 2, 4; other languages load
   none); step 101 waits for the loads, builds the textures and sprite, loads the animation sets
   and starts the fade, then marks the loading done (10000). Returns 1 while not done. */
int r1h_LoadStep59D50(void)
{
    char buf[0x40];
    int k;
    char *p;

    switch (r1h_step3E4B1C) {
    case 0:
        r1h_step3E4B1C = 2;
        break;
    case 2:
        if (!sub_0004F6D0(0xD1))
            sub_0004FAE0(0xD1, sub_00053820(3, sub_0004F6B0(0xD1), 0, 0));
        r1h_step3E4B1C = 3;
        break;
    case 3:
        if (sub_0004F4D0())
            break;
        r1h_step3E4B1C = 4;
        break;
    case 4:
        if (!sub_0004F6D0(0xA0))
            sub_0004FAE0(0xA0, sub_00053820(1, sub_0004F6B0(0xA0), 0, 0));
        r1h_step3E4B1C = 5;
        break;
    case 5:
        if (sub_0004F4D0())
            break;
        r1h_step3E4B1C = 100;
        break;
    case 100:
        r1h_pak3E474C = (char *)sub_00053820(3, 0xC971C, 0, 0);
        r1h_tex3E4B30[0] = -1;
        r1h_tex3E4B30[1] = -1;
        r1h_tex3E4B20[0] = -1;
        r1h_tex3E4B20[1] = -1;
        r1h_tex3E4740[0] = -1;
        r1h_tex3E4740[1] = -1;
        r1h_tex3E4740[2] = -1;
        r1h_tex3E4B28[0] = -1;
        r1h_tex3E4B28[1] = -1;
        sub_00053E20(r1h_files2DD184[0], r1h_pak3E474C);
        sub_00053E20(r1h_files2DD184[1], r1h_pak3E474C + 0x10100);
        sub_00053E20(r1h_files2DD184[2], r1h_pak3E474C + 0x18580);
        sub_00053E20(r1h_files2DD184[10], r1h_pak3E474C + 0xC4F00);
        sub_00053E20(r1h_files2DD184[11], r1h_pak3E474C + 0xC9000);
        sub_00053E20(r1h_files2DD184[12], r1h_pak3E474C + 0xA4E00);
        switch (r1h_GetLang1A87D0()) {
        case 1: k = 0; goto lang;
        case 2: k = 1; goto lang;
        case 3: k = 3; goto lang;
        case 4: k = 2; goto lang;
        case 5: k = 4; goto lang;
        default:
            r1h_lang3E4760 = 0;
            r1h_textOn3E4750 = 0;
            goto loaded;
        }
    lang:
        r1h_lang3E4760 = k;
        r1h_textOn3E4750 = 1;
        sub_0007E0A0(buf, r1h_files2DD184[3], k);
        sub_00053E20(buf, r1h_pak3E474C + 0x21580);
        sub_0007E0A0(buf, r1h_files2DD184[4], r1h_lang3E4760);
        sub_00053E20(buf, r1h_pak3E474C + 0x31680);
        sub_0007E0A0(buf, r1h_files2DD184[5], r1h_lang3E4760);
        sub_00053E20(buf, r1h_pak3E474C + 0x51780);
    loaded:
        r1h_step3E4B1C = 0x65;
        /* fall through */
    case 0x65:
        if (sub_00053CA0(1))
            break;
        r1h_tex3E4B28[0] = sub_00084C00(r1h_pak3E474C + 0xC4F00, 0);
        sub_00014DA0(r1h_pak3E474C + 0xC9000);
        p = r1h_pak3E474C;
        sub_00014D00(p + 0xC9400, p + 0xC9000, r1h_tex3E4B28[0]);
        sub_00014E30(r1h_pak3E474C + 0xC9400, 0, 0.0f, 0.0f, 0);
        r1e_SpreadInit();
        r1h_tex3E4B28[1] = sub_00084C00(r1h_pak3E474C + 0xA4E00, 0);
        r1h_AnimSetLoad(0);
        if (r1h_textOn3E4750 == 1)
            r1h_AnimSetLoad(1);
        sub_00072EB0(r1h_fade428F40, 0);
        sub_00072EE0(r1h_fade428F40, 0, 1.0f, 0);
        r1h_fieldFade3E4770 = sub_00079460() != 0;
        r1h_step3E4B1C = 10000;
        break;
    }
    return r1h_step3E4B1C != 10000;
}
