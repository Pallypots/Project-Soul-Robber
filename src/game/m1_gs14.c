/* Area m1, /GS file 14: save file read and write (data.sav in the save game folder). Names inferred. */
#include "m1.h"
#include <string.h>

int  OOG_STDCALL sub_001BDF37(uint32_t cp, uint32_t flags, const char *s, int n,
                              uint16_t *w, int wn);                   /* MultiByteToWideChar */
int  OOG_STDCALL sub_001BEB15(const char *root, const uint16_t *name, uint32_t disp,
                              uint32_t flags, char *path, uint32_t pathLen); /* XCreateSaveGame */
void *OOG_STDCALL sub_001BCD0D(const char *path, uint32_t access, uint32_t share, void *sa,
                               uint32_t disp, uint32_t attrs, void *tmpl); /* CreateFileA */


int  OOG_STDCALL sub_001BC900(void *h, const void *buf, uint32_t n, uint32_t *put, void *ov); /* WriteFile */
int  OOG_STDCALL sub_001BC9D6(void *h);                              /* FlushFileBuffers */
int  OOG_STDCALL sub_001BC6FD(void *h);                              /* CloseHandle */

extern uint16_t m1_saveName40BF28[0x80];   /* save game name, wide */
extern char m1_saveDir40BE20[0x100];       /* folder returned by XCreateSaveGame */
extern const char m1_strDataSav27B688[];   /* "data.sav" */

/* 0x001A9790: create (or open) the save game named name and write data then its 20-byte
   signature to data.sav.  Returns 0 on success, 1 when the save game cannot be created,
   -1 when the file cannot be opened or the signature cannot be started. */
int m1_SaveWrite1A9790(const char *name, const void *data, uint32_t size)
{
    int result;
    uint32_t put;
    uint32_t digest[5];
    char path[0x100];
    void *h;
    int sig;
    result = 0;
    sub_001BDF37(0, 0, name, -1, m1_saveName40BF28, 0x80);
    if (sub_001BEB15(m1_saveRoot40C040, m1_saveName40BF28, 4, 0, m1_saveDir40BE20, 0xFF) == 0) {
        sub_001C7FDE(path, m1_fmtSS2780E0, m1_saveDir40BE20, m1_strDataSav27B688);
        h = sub_001BCD0D(path, 0x40000000, 0, 0, 2, 0x80, 0);
        if (h == (void *)-1)
            return (int)h;
        sub_001BC900(h, data, size, &put, 0);
        sig = sub_001BE721(0);
        if (sig != -1) {
            sub_001BE735(sig, data, size);
            sub_001BE783(sig, digest);
            sub_001BC900(h, digest, 0x14, &put, 0);
            sub_001BC9D6(h);
            sub_001BC6FD(h);
            return result;
        }
        result = -1;
        sub_001BC9D6(h);
        sub_001BC6FD(h);
        return result;
    }
    result = 1;
    return result;
}


uint32_t OOG_STDCALL sub_001BCCD2(void *h, uint32_t *high);          /* GetFileSize */
int  OOG_STDCALL sub_001BC813(void *h, void *buf, uint32_t n, uint32_t *got, void *ov); /* ReadFile */

/* 0x001A9910: open the existing save game named name and read all of data.sav into
   buf.  Returns 0 on success, 1 when the save game does not exist (error 3), -1 on
   any other error or when the file cannot be opened. */
int m1_SaveRead1A9910(const char *name, void *buf)
{
    volatile int result;
    uint32_t got;
    char path[0x100];
    void *h;
    int err;
    result = 0;
    sub_001BDF37(0, 0, name, -1, m1_saveName40BF28, 0x80);
    err = sub_001BEB15(m1_saveRoot40C040, m1_saveName40BF28, 3, 0, m1_saveDir40BE20, 0xFF);
    if (err == 0) {
        sub_001C7FDE(path, m1_fmtSS2780E0, m1_saveDir40BE20, m1_strDataSav27B688);
        h = sub_001BCD0D(path, 0x80000000, 0, 0, 4, 0x80, 0);
        if (h == (void *)-1)
            return (int)h;
        sub_001BC813(h, buf, sub_001BCCD2(h, 0), &got, 0);
        sub_001BC6FD(h);
        return result;
    }
    if (err == 3) {
        result = 1;
        return result;
    }
    result = -1;
    return result;
}

typedef struct M1SaveSlot14 { char name[12]; } M1SaveSlot14;   /* view of R4dSaveSlot (include/r4d.h) */
extern M1SaveSlot14 r4d_saveSlots3650E0[];                     /* 0x003650E0 */
uint32_t OOG_STDCALL sub_001BEDC3(const char *path);           /* GetFileAttributesA */

/* 0x001A9C30: attributes of data.sav in the save game of slot, or 0 when the
   save game cannot be opened. */
uint32_t m1_SaveProbe1A9C30(int slot)
{
    char path[0x100];
    sub_001BDF37(0, 0, r4d_saveSlots3650E0[slot].name, -1, m1_saveName40BF28, 0x80);
    if (sub_001BEB15(m1_saveRoot40C040, m1_saveName40BF28, 3, 0, m1_saveDir40BE20, 0xFF) == 0) {
        sub_001C7FDE(path, m1_fmtSS2780E0, m1_saveDir40BE20, m1_strDataSav27B688);
        return sub_001BEDC3(path);
    }
    return 0;
}

extern int32_t  r4d_saveLen40BF20;                             /* 0x0040BF20 game data size */
extern uint8_t *r4d_saveBuf40BF24;                             /* 0x0040BF24 file buffer */
extern int32_t  r4d_saveLen40C028;                             /* 0x0040C028 header size */
int      sub_001A9B90(const uint8_t *data, int n, const uint8_t *sig);   /* signature check, 0 = ok */
uint32_t sub_001A9C00(const uint8_t *data, int n);                       /* checksum */

/* 0x001A9E60: load slot's data.sav into the file buffer, check its size, its
   signature and its checksum (stored in the last word of the data, which is
   zeroed for the sum), then copy the game data to out. Returns 0 on success,
   1 when the save game does not exist (error 3), 2 for any other failure. */
int m1_SaveLoad1A9E60(int slot, void *out)
{
    char path[0x100];
    uint32_t got;
    uint32_t size;
    uint32_t n;
    uint32_t *sum;
    uint32_t stored;
    void *h;
    int err;
    int r;

    sub_001BDF37(0, 0, r4d_saveSlots3650E0[slot].name, -1, m1_saveName40BF28, 0x80);
    err = sub_001BEB15(m1_saveRoot40C040, m1_saveName40BF28, 3, 0, m1_saveDir40BE20, 0xFF);
    if (err == 0) {
        sub_001C7FDE(path, m1_fmtSS2780E0, m1_saveDir40BE20, m1_strDataSav27B688);
        h = sub_001BCD0D(path, 0x80000000, 0, 0, 3, 0x80, 0);
        if (h == (void *)-1)
            goto bad;
        size = sub_001BCCD2(h, 0);
        if (size != (uint32_t)(r4d_saveLen40C028 + r4d_saveLen40BF20 + 0x14)) {
            sub_001BC6FD(h);
            goto bad;
        }
        sub_001BC813(h, r4d_saveBuf40BF24, size, &got, 0);
        sub_001BC6FD(h);
        if (sub_001A9B90(r4d_saveBuf40BF24, r4d_saveLen40C028 + r4d_saveLen40BF20,
                         r4d_saveBuf40BF24 + r4d_saveLen40C028 + r4d_saveLen40BF20))
            goto bad;
        sum = (uint32_t *)(r4d_saveBuf40BF24 + r4d_saveLen40C028 + r4d_saveLen40BF20 - 4);
        stored = *sum;
        *sum = 0;
        if (stored != sub_001A9C00(r4d_saveBuf40BF24, r4d_saveLen40C028 + r4d_saveLen40BF20))
            goto bad;
        n = r4d_saveLen40BF20;
        __movsd((unsigned long *)out, (const unsigned long *)r4d_saveBuf40BF24, n >> 2);
        __movsb((unsigned char *)out + (n - (n & 3)), r4d_saveBuf40BF24 + (n - (n & 3)), n & 3);
        return 0;
    }
    r = 1;
    if (err != 3) {
bad:
        r = 2;
    }
    return r;
}
