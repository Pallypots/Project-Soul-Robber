/* Area m1, file 723: entity pools shutdown (0x000EC770). Names inferred. */
#include <stdint.h>

typedef struct M1Ent723 { uint8_t unk000[4]; int32_t a04; int32_t b08; uint8_t live0C; uint8_t unk0D[0x150 - 0x0D]; } M1Ent723;   /* 0x150 bytes */
typedef struct M1Hdr723 { int32_t count00; } M1Hdr723;
typedef struct M1Scene723 { uint8_t unk000[0x1E8]; void *root1E8; } M1Scene723;

extern void      *m1_pool3F59D0;
extern M1Ent723  *m1_pool3F59D4;
extern M1Hdr723  *m1_pool3F59D8;
extern M1Ent723  *m1_pool3F59DC;
extern void      *m1_pool3F59E0;
extern int32_t    m1_pool3F59E8;
extern M1Scene723 *m1_scene42C8E4;

void m1_RemoveComp12EC670(M1Ent723 *e);
void m1_SceneDetach01D030(void *root, void *node);
void sub_00020170(void *p);
void sub_000341A0(M1Ent723 *e);
void sub_0001E550(M1Ent723 *e);
void sub_00053880(void *p);

/* 0x000EC770: when the pools exist, removes the live entries of the
   second pool and frees it, releases every entry of the first pool that
   has both handles, then frees the first pool and its buffer. */
void m1_PoolsFree0EC770(void)
{
    int i;

    if (!m1_pool3F59D4)
        return;
    if (m1_pool3F59DC) {
        for (i = 0; i < m1_pool3F59D8->count00; i++)
            if (m1_pool3F59DC[i].live0C & 1)
                m1_RemoveComp12EC670(&m1_pool3F59DC[i]);
        m1_SceneDetach01D030(m1_scene42C8E4->root1E8, m1_pool3F59D8);
        sub_00020170(m1_pool3F59D8);
        m1_pool3F59DC = 0;
        m1_pool3F59D8 = 0;
    }
    for (i = 0; i < m1_pool3F59E8; i++) {
        if (m1_pool3F59D4[i].a04 != -1 && m1_pool3F59D4[i].b08 != -1) {
            sub_000341A0(&m1_pool3F59D4[i]);
            sub_0001E550(&m1_pool3F59D4[i]);
        }
    }
    sub_00020170(m1_pool3F59D0);
    m1_pool3F59D4 = 0;
    m1_pool3F59D0 = 0;
    sub_00053880(m1_pool3F59E0);
    m1_pool3F59E0 = 0;
}
