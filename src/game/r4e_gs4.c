/* Area r4e, /GS file 4: sound bank load step (0x001ACF30). Names inferred.
   The format text at 0x0027B990 and the bank name table at 0x00337F08 are
   referenced by address only. */
#include <stdint.h>

typedef struct R4eStrFile4 {      /* streamed file (same layout as R4fStrFile) */
    uint8_t  name00[0x1C];
    uint32_t mode1C;
    void    *h20;
    uint32_t size24;              /* +0x24 file size */
    uint32_t cap28;
    void    *buf2C;               /* +0x2C read buffer */
    int32_t  open30;
    int32_t  err34;               /* +0x34 error code */
    int32_t  f38;
    uint8_t  ov3C[0x10];
    void    *event4C;
} R4eStrFile4;                    /* 0x50 bytes */

typedef struct R4eBankName4 { char name[0x14]; } R4eBankName4;

typedef struct R4eBankLoad4 {
    int32_t     id;               /* +0x00 bank number */
    void       *wave;             /* +0x04 wave bank made from the first file */
    R4eStrFile4 waveFile;         /* +0x08 */
    void       *sound;            /* +0x58 sound bank */
    R4eStrFile4 soundFile;        /* +0x5C */
    int32_t     state;            /* +0xAC 1: wave file pending, 2: sound file pending */
    int32_t     result;           /* +0xB0 */
} R4eBankLoad4;

extern void        *m1_sfxDev40E690;
extern R4eBankName4 r4f_bankNames337F08[];
extern char         r4e_bankFmt27B990[];
void r4f_FileClose(R4eStrFile4 *f);                    /* regargs: f=ECX */
int  r4e_FileDone1A37E0(R4eStrFile4 *f);               /* regargs: f=ECX */
int  r4e_FileOk1A37F0(R4eStrFile4 *f);                 /* regargs: f=ECX */
int  r4f_FileOpen1A3D60(R4eStrFile4 *f, const char *name, int mode);   /* regargs: f=ECX */
void sub_002224A2(void *dev, void *wave);
void sub_002223DD(void *dev, void *buf, uint32_t size, void **out);
int  r4e_WaveCreate222420(void *dev, void *buf, uint32_t size, void **out);
int  sub_001C7FDE(char *dst, const char *fmt, ...);

/* 0x1ACF30: one step of loading bank b->id. State 1: when the wave file has read,
   create the wave bank (error 5 if that fails), then open the sound file (state 2; on
   failure free the wave bank, error 3). State 2: when the sound file has read, create the
   sound bank (state 3). A read error closes the files (error 2 or 4). regargs: b=ECX. */
int r4e_BankStep1ACF30(R4eBankLoad4 *b)
{
    char name[0x100];
    R4eStrFile4 *f;
    void *buf;
    uint32_t size;
    volatile int r1 = 1, r2 = 2, r3 = 3, r4 = 4, r5 = 5, r0 = 0;   /* one exit each */

    switch (b->state) {
    case 2:
        if (b->soundFile.err34) {
            r4f_FileClose(&b->soundFile);
            sub_002224A2(m1_sfxDev40E690, b->wave);
            b->wave = 0;
            r4f_FileClose(&b->waveFile);
            b->result = 4;
            return r4;
        }
        f = &b->soundFile;
        if (!r4e_FileDone1A37E0(f))
            break;
        size = r4e_FileOk1A37F0(f) ? f->size24 : 0;
        buf = r4e_FileDone1A37E0(f) ? f->buf2C : 0;
        sub_002223DD(m1_sfxDev40E690, buf, size, &b->sound);
        b->state = 3;
        return r3;
    case 1:
        if (b->waveFile.err34) {
            r4f_FileClose(&b->waveFile);
            b->result = 2;
            return r2;
        }
        f = &b->waveFile;
        if (!r4e_FileDone1A37E0(f))
            break;
        size = r4e_FileOk1A37F0(f) ? f->size24 : 0;
        buf = r4e_FileDone1A37E0(f) ? f->buf2C : 0;
        if (r4e_WaveCreate222420(m1_sfxDev40E690, buf, size, &b->wave)) {
            r4f_FileClose(f);
            b->result = 5;
            return r5;
        }
        sub_001C7FDE(name, r4e_bankFmt27B990, &r4f_bankNames337F08[b->id], &r4f_bankNames337F08[b->id]);
        if (r4f_FileOpen1A3D60(&b->soundFile, name, 10)) {
            sub_002224A2(m1_sfxDev40E690, b->wave);
            b->wave = 0;
            r4f_FileClose(f);
            b->result = 3;
            return r1;
        }
        b->state = 2;
        break;
    }
    return r0;
}
