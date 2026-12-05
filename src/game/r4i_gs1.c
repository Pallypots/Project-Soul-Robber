/* Area r4i, /GS file 1: XACT stream bank loader (0x001AB880). Names inferred. */
#include "r4i.h"

int   sub_001C7FDE(char *buf, const char *fmt, ...);                 /* CRT sprintf */
void *OOG_STDCALL sub_001BCD0D(const char *path, uint32_t access, uint32_t share, void *sa,
                               uint32_t disp, uint32_t attrs, void *tmpl); /* CreateFileA */
void  sub_001A7A70(void);                                            /* fatal error */
void  OOG_STDCALL sub_002225ED(void *dev, R4iDrvStat *st);           /* wait for the engine */

/* XACT wave bank streaming parameters: file, offset, packet size, packet count. */
typedef struct R4iStreamParams { void *file; uint32_t offset; uint32_t packetSize; uint32_t packets; } R4iStreamParams;
void  OOG_STDCALL sub_00222463(void *dev, R4iStreamParams *p, int32_t *outId); /* create stream wave bank */
void  OOG_STDCALL sub_002223DD(void *dev, void *data, uint32_t size, void **outBank); /* create sound bank */
extern const char r4i_fmtXwb27B6FC[];     /* "d:\XACT_data\stream_data\%s.xwb" */
extern const char r4i_fmtXsb27B81C[];     /* "d:\XACT_data\stream_data\%s.xsb" */

/* 0x001AB880: open the streaming wave bank <name>.xwb and register it, then load the
   sound bank <name>.xsb into engine slot id; a missing file is fatal. */
void sub_001AB880(int id, const char *name)
{
    uint32_t size = 0;
    void *data;
    R4iStreamParams sp;
    R4iDrvStat st;
    char path[0x28];
    void *h;
    sub_001C7FDE(path, r4i_fmtXwb27B6FC, name);
    h = sub_001BCD0D(path, 0x80000000, 1, 0, 3, 0x60000000, 0);
    sp.file = h;
    sp.offset = 0;
    sp.packetSize = 800;
    sp.packets = 800;
    if (h == (void *)-1)
        sub_001A7A70();
    sub_00222463(r4i_dev40E690, &sp, &r4i_devId40E694);
    sub_00223F9C();
    sub_002225ED(r4i_dev40E690, &st);
    data = 0;
    sub_001C7FDE(path, r4i_fmtXsb27B81C, name);
    if (r4f_FileLoad(path, &data, &size) == (int)0x80004005)
        sub_001A7A70();
    sub_002223DD(r4i_dev40E690, data, size, &r4f_engines40C868[id]);
    sub_00223F9C();
    sub_002225ED(r4i_dev40E690, &st);
}
