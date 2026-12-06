/* Area r4i, /GS file 2: background-music bank loader (0x001AB9B0). Names inferred. */
#include "r4i.h"
#include "r4f.h"

int   sub_001C7FDE(char *buf, const char *fmt, ...);                 /* CRT sprintf */
void *OOG_STDCALL sub_001BCD0D(const char *path, uint32_t access, uint32_t share, void *sa,
                               uint32_t disp, uint32_t attrs, void *tmpl); /* CreateFileA */
void  sub_001A7A70(void);                                            /* fatal error */
void  OOG_STDCALL sub_002225ED(void *dev, R4iDrvStat *st);           /* wait for the engine */

/* XACT wave bank streaming parameters: file, offset, packet size, packet count. */
typedef struct R4iStreamParams { void *file; uint32_t offset; uint32_t packetSize; uint32_t packets; } R4iStreamParams;
void  OOG_STDCALL sub_00222463(void *dev, R4iStreamParams *p, int32_t *outId); /* create stream wave bank */
void  OOG_STDCALL sub_002223DD(void *dev, void *data, uint32_t size, void **outBank); /* create sound bank */
extern const char r4i_pathBgmA27B8D4[];   /* "d:\XACT_data\stream_data\BGM_A.xwb" */
extern const char r4i_pathBgmB27B8B0[];   /* "d:\XACT_data\stream_data\BGM_B.xwb" */
extern const char r4i_pathBgmBtl27B888[]; /* "d:\XACT_data\stream_data\BGM_BTL.xwb" */
extern const char r4i_pathBgmWav27B860[]; /* "d:\XACT_data\stream_data\BGM_WAV.xwb" */
extern const char r4i_pathBgmXsb27B83C[]; /* "d:\XACT_data\stream_data\BGM.xsb" */

/* 0x001AB9B0: register the four streaming BGM wave banks (A, B, battle, wave), then
   load BGM.xsb into engine slot 0; a missing file is fatal. */
void r4i_LoadBgmBanks(void)
{
    uint32_t size;
    void *data;
    R4iStreamParams sp;
    R4iDrvStat st;
    char path[0x28];
    void *h;
    sub_001C7FDE(path, r4i_pathBgmA27B8D4);
    h = sub_001BCD0D(path, 0x80000000, 1, 0, 3, 0x60000000, 0);
    sp.file = h;
    sp.offset = 0;
    sp.packetSize = 0x578;
    sp.packets = 0x578;
    if (h == (void *)-1)
        sub_001A7A70();
    sub_00222463(r4i_dev40E690, &sp, &r4i_devId40E694);
    sub_001C7FDE(path, r4i_pathBgmB27B8B0);
    h = sub_001BCD0D(path, 0x80000000, 1, 0, 3, 0x60000000, 0);
    sp.file = h;
    sp.offset = 0;
    sp.packetSize = 0x578;
    sp.packets = 0x578;
    if (h == (void *)-1)
        sub_001A7A70();
    sub_00222463(r4i_dev40E690, &sp, &r4i_devId40E694);
    sub_001C7FDE(path, r4i_pathBgmBtl27B888);
    h = sub_001BCD0D(path, 0x80000000, 1, 0, 3, 0x60000000, 0);
    sp.file = h;
    sp.offset = 0;
    sp.packetSize = 800;
    sp.packets = 800;
    if (h == (void *)-1)
        sub_001A7A70();
    sub_00223F9C();
    sub_002225ED(r4i_dev40E690, &st);
    sub_00222463(r4i_dev40E690, &sp, &r4i_devId40E694);
    sub_001C7FDE(path, r4i_pathBgmWav27B860);
    h = sub_001BCD0D(path, 0x80000000, 1, 0, 3, 0x60000000, 0);
    sp.file = h;
    sp.offset = 0;
    sp.packetSize = 600;
    sp.packets = 600;
    if (h == (void *)-1)
        sub_001A7A70();
    sub_00222463(r4i_dev40E690, &sp, &r4i_devId40E694);
    sub_00223F9C();
    sub_002225ED(r4i_dev40E690, &st);
    size = 0;
    data = 0;
    sub_001C7FDE(path, r4i_pathBgmXsb27B83C);
    if (r4f_FileLoad(path, &data, &size) == (int)0x80004005)
        sub_001A7A70();
    sub_002223DD(r4i_dev40E690, data, size, &r4f_engines40C868[0]);
    sub_00223F9C();
    sub_002225ED(r4i_dev40E690, &st);
}
