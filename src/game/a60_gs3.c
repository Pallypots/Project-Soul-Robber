/* Area a60, /GS file 3: directory part of a path (0x000133E0). Names inferred. */
#include <stdint.h>
#include <string.h>

extern char r1b_name37B160[];                    /* 0x0037B160 result buffer */
char *r1b_NextSegment(char **pp);               /* 0x00013300, regargs: pp=EDX */
extern const char a60_slash25FB08[];           /* 0x0025FB08 "/" */

/* 0x000133E0: rebuild path from its segments into the shared buffer, leaving
   out the last segment, so the result is the directory with a trailing '/'
   (empty for a bare name). Returns the buffer. */
char *sub_000133E0(char *path)
{
    char seg[0x40];
    char *s;

    r1b_name37B160[0] = 0;
    seg[0] = 0;
    while ((s = r1b_NextSegment(&path)) != 0) {
        strcat(r1b_name37B160, seg);
        strcpy(seg, s);
        *(uint16_t *)(seg + strlen(seg)) = *(const uint16_t *)a60_slash25FB08;   /* strcat(seg, "/") */
    }
    return r1b_name37B160;
}
