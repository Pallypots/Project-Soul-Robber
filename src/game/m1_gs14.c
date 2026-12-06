/* Area m1, /GS file 14: save file read and write (data.sav in the save game folder). Names inferred. */
#include "m1.h"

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
