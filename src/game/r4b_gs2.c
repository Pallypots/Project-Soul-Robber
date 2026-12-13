/* Area r4b, /GS file 2: open a movie (0x001A7C10). Names inferred. */
#include "r4b.h"

typedef struct R4bBinkSum { uint8_t raw[0x80]; } R4bBinkSum;   /* filled by 0x22D5F0 */
extern char        r4b_movieNames3635E0[][0xFF];
extern const char  r4b_fmtMovie27B64C[];   /* "d:\Movie\%s" */
extern int32_t     a1a_g40B138, a1a_g40B13C, a1a_g40B130;
extern uint8_t     a1a_b40B145;
extern R4bBinkSum  a1a_sum40B190;
int     sub_001C7FDE(char *buf, const char *fmt, ...);                         /* sprintf */
void    OOG_STDCALL sub_0022D300(int n, int32_t *tracks);                      /* sound tracks to use */
R4bBink *OOG_STDCALL sub_0022D610(const char *path, uint32_t flags);           /* open */
void    OOG_STDCALL sub_0022E790(R4bBink *b, int track, int32_t *bins, int n); /* mix bins */
void    OOG_STDCALL sub_0022D5F0(R4bBink *b, R4bBinkSum *s);
void    OOG_STDCALL sub_0022D540(R4bBink *b, R4bBinkSum *s);
int     r4b_VoiceSetAlloc(int a, R4bVoiceSet *s);

/* 0x001A7C10: open movie id from d:\Movie (unless one is playing): use
   sound tracks 0..3 mixed to bins {0,1} {2} {3} {4,5}, read its summary
   and allocate its surfaces, then mark it playing. Movie 0x16 opens with
   extra flag 0x200000. Returns 1 when the file cannot be opened, else 0.
   The failure exit returns a volatile so it keeps its own cookie check. */
int r4b_MovieOpen1A7C10(int id)
{
    int32_t bins[2];
    int32_t tracks[4];
    char path[0x100];

    if (a1a_b40B144 == 0) {
        r4b_g40B140 = id;
        a1a_g40B138 = 0;
        a1a_g40B13C = 0;
        a1a_b40B145 = 0;
        sub_001C7FDE(path, r4b_fmtMovie27B64C, r4b_movieNames3635E0[id]);
        tracks[0] = 0;
        tracks[1] = 1;
        tracks[2] = 2;
        tracks[3] = 3;
        sub_0022D300(4, tracks);
        if (id == 0x16)
            a1a_g40B148 = sub_0022D610(path, 0x284400);
        else
            a1a_g40B148 = sub_0022D610(path, 0x84400);
        if (a1a_g40B148 == 0) {
            volatile int16_t one = 1;
            return one;
        }
        bins[0] = 0;
        bins[1] = 1;
        sub_0022E790(a1a_g40B148, 0, bins, 2);
        bins[0] = 2;
        sub_0022E790(a1a_g40B148, 1, bins, 1);
        bins[0] = 3;
        sub_0022E790(a1a_g40B148, 2, bins, 1);
        bins[0] = 4;
        bins[1] = 5;
        sub_0022E790(a1a_g40B148, 3, bins, 2);
        SwitchToThread();
        sub_0022D5F0(a1a_g40B148, &a1a_sum40B190);
        if (a1a_g40B148 != 0) {
            sub_0022D540(a1a_g40B148, &a1a_sum40B190);
            r4b_VoiceSetAlloc(a1a_g40F124, &a1a_g40B150);
            SwitchToThread();
        }
        a1a_g40B130 = 0;
        a1a_b40B144 = 1;
        a1a_b40B145 = 0;
    }
    return 0;
}
