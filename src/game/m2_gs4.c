/* Area m2, /GS file 4: stream table loader (0x0004FC40). Names inferred. */
#include <stdint.h>
#include <string.h>

typedef struct M2Str16b { uint32_t w[4]; } M2Str16b;
#pragma pack(push, 1)
typedef struct M2Str5b { uint32_t w; uint8_t b; } M2Str5b;
#pragma pack(pop)
typedef struct M2Str4b { uint32_t w; } M2Str4b;

typedef struct M2StreamG4 { int32_t lz0; const char *name4; uint8_t unk08[4]; int32_t rawC; int32_t size10; int32_t pos14; void *buf18; int32_t state1C; } M2StreamG4;
/* the same record seen from its name field (+4), as the inf-table loop walks it */
typedef struct M2StreamV4 { const char *name4; uint8_t unk08[4]; int32_t rawC; int32_t size10; int32_t pos14; void *buf18; int32_t state1C; int32_t nextLz; } M2StreamV4;
typedef struct M2InfEnt { char name[8]; int32_t size8; int32_t posC; } M2InfEnt;
typedef struct M2InfHdr { uint32_t magic; uint8_t unk04[4]; int32_t count8; int32_t dirSizeC; M2InfEnt ent[1]; } M2InfHdr;
typedef struct M2DirEnt { uint8_t unk00[0x18]; int32_t pos18; int32_t size1C; } M2DirEnt;
typedef struct M2DirHdr { uint32_t magic; uint8_t unk04[0x18]; uint32_t count1C; M2DirEnt ent[1]; } M2DirHdr;
typedef struct M2StmHdr { uint8_t unk00[0x18]; int32_t dirSize18; uint32_t dirCount1C; } M2StmHdr;

extern int         a50_streamState;          /* 0x003E0DB8 */
extern int         a50_streamHandle;         /* 0x003E0D68 */
extern M2StreamG4  m1_streams2C8900[0x21E];  /* 0x002C8900 */
extern int         m2_infFile2CCCC0;         /* 0x002CCCC0 */
extern M2InfHdr   *m2_infBuf3E11F4;          /* 0x003E11F4 */
extern int         m2_dirSize3E0D6C;         /* 0x003E0D6C */
extern M2DirHdr   *m2_dir3E0D70;             /* 0x003E0D70 */
extern uint32_t    m2_dirCount3E0D74;        /* 0x003E0D74 */
extern M2StmHdr    m2_stmHdr3E0D90;          /* 0x003E0D90 */
extern uint32_t    m2_dirIdx3E11F8;          /* 0x003E11F8 */
extern M2DirEnt   *m2_dirEnt3E0D64;          /* 0x003E0D64 */
extern M2StreamG4 *m2_dirSlot3E0D60;         /* 0x003E0D60 */
extern const char  m2_strInf2C88EC[];        /* "host0:data.inf" */
extern const char  m2_strStmFile2C88DC[];    /* "host0:data.stm" */
extern const M2Str16b m2_strStmDir26B83C;    /* "host0:stm_data/" */
extern const M2Str5b  m2_strStm26B834;       /* ".stm" */
extern const M2Str4b  m2_strLz26B830;        /* ".lz" */

int   sub_001A8210(const char *path, int mode);
int   sub_0004FA50(int fd /*ECX*/);                 /* nonzero while busy */
void *sub_00053820(int heap, int size, int a, int b);
void  m1_Stub102FA0(int a);
void  r4b_FileReadAsync(int fd, void *buf, int size);
void  r4b_FileClose(int fd);
int   r4b_FileReadPoll(int fd, int a, int *st);
int   r4b_FileSeek(int fd, int pos, int whence);
int   sub_001C81A0(const char *a, const char *b, int n);   /* strncmp */
void  sub_00053880(void *p);                                /* free */
M2StreamG4 *sub_0004F8E0(M2DirEnt *e /*EDI*/);              /* stream entry for a dir entry */
int   sub_000314F0(void *hdr);                              /* unpacked size */
void *sub_00053AB0(int size, int a, int tag);

/* 0x4FC40: stream table loader, one step per call (returns 1 while busy, 0 when
   a phase finishes): states 0-4 read host0:data.inf and fill each stream's size
   and position; 5-8 read the data.stm directory and set positions; 9 sizes each
   stream from its own .stm/.lz file; 10-160 re-read the directory and each
   entry's header in turn. A bad magic hangs. Security-cookie function. */
int m2_StreamTable4FC40(void)
{
    char path[0x100];
    uint8_t h10[0x10];
    uint8_t h20[0x20];
    int st;
    M2StreamG4 *s;
    M2StreamV4 *volatile v;     /* pinned walk pointer keeps the +4 base */
    int32_t *volatile p10;      /* walks size10, the original's base register */
    M2InfEnt *ie;
    M2DirEnt *de;
    M2StreamG4 *r;
    char *d;
    int i, f;
    uint32_t n;
    volatile uint32_t lt;

    switch (a50_streamState) {
    case 0:
        m2_infFile2CCCC0 = sub_001A8210(m2_strInf2C88EC, 0x8001);
        a50_streamState = 1;
        break;
    case 1:
        if (sub_0004FA50(m2_infFile2CCCC0))
            break;
        a50_streamState = 2;
    case 2: {
        void *p;
        int fd;
        m2_infBuf3E11F4 = p = sub_00053820(10, 0x1800, 0, 0);
        fd = m2_infFile2CCCC0;
        m1_Stub102FA0(0);
        r4b_FileReadAsync(fd, p, 0x1800);
        a50_streamState = 3;
    }
    case 3:
        if (sub_0004FA50(m2_infFile2CCCC0))
            break;
        r4b_FileClose(m2_infFile2CCCC0);
        a50_streamState = 4;
    case 4:
        if (r4b_FileReadPoll(m2_infFile2CCCC0, 1, &st))
            break;
        if (m2_infBuf3E11F4->magic == 0x464E4940) {
            for (v = (M2StreamV4 *)&m1_streams2C8900[0].name4; v < (M2StreamV4 *)&m1_streams2C8900[0x21D].name4; v++) {
                if (v->name4 == 0)
                    break;
                for (i = 0, ie = m2_infBuf3E11F4->ent; i < m2_infBuf3E11F4->count8; i++, ie++) {
                    if (sub_001C81A0(v->name4, ie->name, 8) == 0) {
                        v->rawC = ie->size8;
                        v->size10 = ie->posC;
                        v->pos14 = 0;
                        v->buf18 = 0;
                        v->state1C = 0;
                        break;
                    }
                }
            }
            m2_dirSize3E0D6C = m2_infBuf3E11F4->dirSizeC;
            sub_00053880(m2_infBuf3E11F4);
            {
                volatile int16_t done = 0;
                return done;
            }
        }
        sub_00053880(m2_infBuf3E11F4);
        for (;;);
    case 5:
        a50_streamHandle = sub_001A8210(m2_strStmFile2C88DC, 0x8001);
        a50_streamState = 7;
    case 6:
        if (r4b_FileReadPoll(0, 1, &st))
            break;
        a50_streamState = 7;
    case 7: {
        void *p;
        int size, fd;
        if (a50_streamHandle < 0)
            for (;;);
        m2_dir3E0D70 = p = sub_00053820(8, m2_dirSize3E0D6C, 0, 0);
        size = m2_dirSize3E0D6C;
        fd = a50_streamHandle;
        m1_Stub102FA0(0);
        r4b_FileReadAsync(fd, p, size);
        a50_streamState = 8;
    }
    case 8:
        if (r4b_FileReadPoll(a50_streamHandle, 1, &st))
            break;
        if (m2_dir3E0D70->magic != 0x4D545340)
            for (;;);
        m2_dirCount3E0D74 = m2_dir3E0D70->count1C;
        for (n = 0, de = m2_dir3E0D70->ent; n < m2_dir3E0D70->count1C; n++, de++) {
            r = sub_0004F8E0(de);
            if (r)
                r->pos14 = de->pos18;
        }
        {
            volatile int done = 0;
            return done;
        }
    case 9:
        for (p10 = &m1_streams2C8900[0].size10; p10 < &m1_streams2C8900[0x21D].size10; p10 += 8) {
            s = (M2StreamG4 *)((uint8_t *)p10 - 0x10);
            *(M2Str16b *)path = m2_strStmDir26B83C;
            strcat(path, s->name4);
            if (s->lz0 == 0) {
                for (d = path; *d; d++) ;
                *(M2Str5b *)d = m2_strStm26B834;
                f = sub_001A8210(path, 1);
                if (f < 0)
                    continue;
                s->rawC = r4b_FileSeek(f, 0, 2);
                r4b_FileSeek(f, 0, 0);
                r4b_FileReadAsync(f, h20, 0x20);
                r4b_FileClose(f);
                s->size10 = *(int32_t *)(h20 + 0x18);
            } else {
                for (d = path; *d; d++) ;
                *(M2Str4b *)d = m2_strLz26B830;
                f = sub_001A8210(path, 1);
                if (f < 0)
                    continue;
                s->size10 = r4b_FileSeek(f, 0, 2);
                r4b_FileSeek(f, 0, 0);
                r4b_FileReadAsync(f, h10, 0x10);
                r4b_FileClose(f);
                s->rawC = sub_000314F0(h10);
            }
            s->pos14 = 0;
        }
    case 170: {
            volatile int8_t done = 0;
            return done;
        }
    case 10:
        r4b_FileSeek(a50_streamHandle, 0, 0);
        a50_streamState = 20;
        break;
    case 20:
        if (sub_0004FA50(a50_streamHandle))
            break;
        a50_streamState = 30;
    case 30: {
        int fd = a50_streamHandle;
        m1_Stub102FA0(0);
        r4b_FileReadAsync(fd, &m2_stmHdr3E0D90, 0x20);
        a50_streamState = 40;
        break;
    }
    case 40:
        if (sub_0004FA50(a50_streamHandle))
            break;
        a50_streamState = 50;
    case 50:
        m2_dirSize3E0D6C = m2_stmHdr3E0D90.dirSize18;
        m2_dir3E0D70 = sub_00053AB0(m2_stmHdr3E0D90.dirSize18, 0, 0xA69);
        m2_dirCount3E0D74 = m2_stmHdr3E0D90.dirCount1C;
        a50_streamState = 60;
        break;
    case 60:
        r4b_FileSeek(a50_streamHandle, 0, 0);
        a50_streamState = 70;
    case 70:
        if (r4b_FileReadPoll(a50_streamHandle, 1, &st))
            break;
        a50_streamState = 80;
    case 80: {
        int size = m2_dirSize3E0D6C;
        void *p = m2_dir3E0D70;
        int fd = a50_streamHandle;
        m1_Stub102FA0(0);
        r4b_FileReadAsync(fd, p, size);
        a50_streamState = 90;
    }
    case 90:
        if (r4b_FileReadPoll(a50_streamHandle, 1, &st))
            break;
    case 100:
        m2_dirIdx3E11F8 = 0;
        a50_streamState = 110;
    case 110:
        m2_dirEnt3E0D64 = (M2DirEnt *)((uint8_t *)m2_dir3E0D70 + (m2_dirIdx3E11F8 + 1) * 0x20);
        m2_dirSlot3E0D60 = r = sub_0004F8E0(m2_dirEnt3E0D64);
        if (r == 0) {
            a50_streamState = 0xA0;
            break;
        }
        if (r->lz0 == 0)
            r->rawC = (m2_dirEnt3E0D64->size1C + 0xF) & ~0xF;
        else
            r->size10 = (m2_dirEnt3E0D64->size1C + 0xF) & ~0xF;
        r->pos14 = m2_dirEnt3E0D64->pos18;
        a50_streamState = 0x78;
        break;
    case 120:
        r4b_FileSeek(a50_streamHandle, m2_dirSlot3E0D60->pos14, 0);
        a50_streamState = 130;
    case 130:
        if (r4b_FileReadPoll(a50_streamHandle, 1, &st))
            break;
        a50_streamState = 140;
    case 140: {
        int fd = a50_streamHandle;
        m1_Stub102FA0(0);
        r4b_FileReadAsync(fd, &m2_stmHdr3E0D90, 0x20);
        a50_streamState = 150;
    }
    case 150:
        if (r4b_FileReadPoll(a50_streamHandle, 1, &st))
            break;
        if (m2_dirSlot3E0D60->lz0 == 0)
            m2_dirSlot3E0D60->size10 = m2_stmHdr3E0D90.dirSize18;
        else
            m2_dirSlot3E0D60->rawC = sub_000314F0(&m2_stmHdr3E0D90);
        m2_dirSlot3E0D60->buf18 = 0;
        m2_dirSlot3E0D60->state1C = 0;
    case 160:
        m2_dirIdx3E11F8++;
        lt = m2_dirIdx3E11F8 < m2_dirCount3E0D74;
        a50_streamState = ((lt - 1) & 0x3C) + 0x6E;
        break;
    }
    return 1;
}
