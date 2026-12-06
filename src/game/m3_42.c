/* Area m3, file 42: light command parser (0xD5CA0). Names inferred. */
#include <stdint.h>
#include "m3_light.h"

extern const char m2_keyCode26F8C8[];   /* "CODE" */
extern const char m3_keyParam2772E0[];  /* "PARAM" */
extern const char m3_keyShot2772D8[];   /* "SHOT" */
extern const char m3_keyFix2772D4[];    /* "FIX" */
extern const char m3_keyRelease2772CC[];/* "RELEASE" */
extern const char m3_keyTop2772C8[];    /* "TOP" */
extern const char m3_keyDispOff2772BC[];/* "DISP_OFF" */
extern const char m3_keyDelay2772B4[];  /* "DELAY" */
extern const char r1b_fmtF[];           /* "%f" */
extern const char r1b_fmtD[];           /* "%d" */

char *sub_00013480(void *o);
char *sub_00012FA0(char **pp);
char *r1b_FindKey(char *s, const char *key);
int   r1b_ParseHex(char *s);
void *sub_00083120(void *o, int id);
M3LtCmd23 *sub_00082F70(void *list, void (*fn)(M3LtCmd23 *));
char *r1b_NextToken(char **pp);
int   r1b_sscanf(const char *s, const char *fmt, ...);
void  m3_LightCmdD5B80(M3LtCmd23 *c);

/* 0x000D5CA0: for every line of the object's command text with a CODE (hex id) whose
   light list exists, adds a light command (applied by 0xD5B80) and fills it from the
   PARAM (8 values, defaults 1,0.5,0,1,0.5,0.5,0.5,1), SHOT/FIX (flag 1/2 and two values),
   RELEASE (flag 4 and one value), TOP (int), DISP_OFF and DELAY keys. */
void m3_ParseLightCmdsD5CA0(void *o)
{
    char *it;
    char *line, *key, *s;
    void *list;
    M3LtCmd23 *c;
    float f[8];

    it = 0;
    key = 0;
    f[0] = 0.0f; f[1] = 0.0f; f[2] = 0.0f; f[3] = 0.0f;
    f[4] = 0.0f; f[5] = 0.0f; f[6] = 0.0f; f[7] = 0.0f;
    it = sub_00013480(o);
    if (it == 0)
        return;
    while ((line = sub_00012FA0(&it)) != 0) {
        key = r1b_FindKey(line, m2_keyCode26F8C8);
        if (key == 0)
            continue;
        list = sub_00083120(o, r1b_ParseHex(key));
        if (list == 0)
            continue;
        c = sub_00082F70(list, m3_LightCmdD5B80);
        if (c == 0)
            continue;
        key = r1b_FindKey(line, m3_keyParam2772E0);
        if (key) {
            f[0] = 1.0f; f[1] = 0.5f; f[2] = 0.0f; f[3] = 1.0f;
            f[4] = 0.5f; f[5] = 0.5f; f[6] = 0.5f; f[7] = 1.0f;
            if ((s = r1b_NextToken(&key)) != 0) r1b_sscanf(s, r1b_fmtF, &f[0]);
            if ((s = r1b_NextToken(&key)) != 0) r1b_sscanf(s, r1b_fmtF, &f[1]);
            if ((s = r1b_NextToken(&key)) != 0) r1b_sscanf(s, r1b_fmtF, &f[2]);
            if ((s = r1b_NextToken(&key)) != 0) r1b_sscanf(s, r1b_fmtF, &f[3]);
            if ((s = r1b_NextToken(&key)) != 0) r1b_sscanf(s, r1b_fmtF, &f[4]);
            if ((s = r1b_NextToken(&key)) != 0) r1b_sscanf(s, r1b_fmtF, &f[5]);
            if ((s = r1b_NextToken(&key)) != 0) r1b_sscanf(s, r1b_fmtF, &f[6]);
            if ((s = r1b_NextToken(&key)) != 0) r1b_sscanf(s, r1b_fmtF, &f[7]);
            c->v10.f[4] = f[0];
            c->v10.f[5] = f[1];
            c->v10.f[6] = f[2];
            c->v10.f[7] = f[3];
            c->v10.f[0] = f[4];
            c->v10.f[1] = f[5];
            c->v10.f[2] = f[6];
            c->v10.f[3] = f[7];
        }
        c->i30 = 0;
        c->f34 = 0.0f;
        c->f38 = 0.0f;
        key = r1b_FindKey(line, m3_keyShot2772D8);
        if (key) {
            c->i30 |= 1;
            if ((s = r1b_NextToken(&key)) != 0) r1b_sscanf(s, r1b_fmtF, &c->f34);
            if ((s = r1b_NextToken(&key)) != 0) r1b_sscanf(s, r1b_fmtF, &c->f38);
        }
        key = r1b_FindKey(line, m3_keyFix2772D4);
        if (key) {
            c->i30 |= 2;
            if ((s = r1b_NextToken(&key)) != 0) r1b_sscanf(s, r1b_fmtF, &c->f34);
            if ((s = r1b_NextToken(&key)) != 0) r1b_sscanf(s, r1b_fmtF, &c->f38);
        }
        key = r1b_FindKey(line, m3_keyRelease2772CC);
        if (key) {
            c->i30 |= 4;
            if ((s = r1b_NextToken(&key)) != 0) r1b_sscanf(s, r1b_fmtF, &c->f34);
        }
        key = r1b_FindKey(line, m3_keyTop2772C8);
        if (key) {
            if ((s = r1b_NextToken(&key)) != 0) r1b_sscanf(s, r1b_fmtD, &c->i40);
        }
        key = r1b_FindKey(line, m3_keyDispOff2772BC);
        if (key)
            c->f44 |= 1;
        key = r1b_FindKey(line, m3_keyDelay2772B4);
        if (key) {
            if ((s = r1b_NextToken(&key)) != 0) r1b_sscanf(s, r1b_fmtF, &c->f48);
        }
    }
}
