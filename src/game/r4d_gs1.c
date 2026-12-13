/* Area r4d, /GS file 1: save data size query (0x001A9A90). Names inferred. */
#include <stdint.h>

extern uint16_t m1_saveName40BF28[0x80];   /* wide save name */
extern char     m1_saveDir40BE20[0x100];
extern char     m1_saveRoot40C040[];
extern const char m1_fmtSS2780E0[];        /* "%s%s" style */
extern const char m1_strDataSav27B688[];
int   sub_001BDF37(int cp, int flags, const char *src, int n, uint16_t *dst, int cap);   /* MultiByteToWideChar */
int   sub_001BEB15(const char *root, const uint16_t *name, int flags, int x, char *dir, int cap);   /* XCreateSaveGame */
int   sub_001C7FDE(char *buf, const char *fmt, ...);   /* sprintf */
void *sub_001BCD0D(const char *path, uint32_t access, int share, void *sa, int disp, int attr, void *tmpl);   /* CreateFile */
uint32_t sub_001BCCD2(void *h, uint32_t *hi);   /* GetFileSize */
int   sub_001BC6FD(void *h);                     /* CloseHandle */

/* 0x001A9A90: look up the save called name: returns 1 when the save
   container call reports an error, -1 when its data file cannot be opened,
   else 0 with the data file's size in *size. Three /GS exits like the
   original: the error exit is the else arm (so it is laid out last) and
   returns a volatile 1 (keeps its own cookie check). */
int r4d_SaveSize1A9A90(const char *name, uint32_t *size)
{
    char path[0x100];
    void *h;
    int r = 0;

    *size = 0;
    sub_001BDF37(0, 0, name, -1, m1_saveName40BF28, 0x80);
    if (sub_001BEB15(m1_saveRoot40C040, m1_saveName40BF28, 3, 0, m1_saveDir40BE20, 0xFF) == 0) {
        sub_001C7FDE(path, m1_fmtSS2780E0, m1_saveDir40BE20, m1_strDataSav27B688);
        h = sub_001BCD0D(path, 0x80000000, 0, 0, 3, 0x80, 0);
        if (h == (void *)-1)
            return (int)h;
        *size = sub_001BCCD2(h, 0);
        sub_001BC6FD(h);
        return r;
    } else {
        volatile int one = 1;
        return one;
    }
}
