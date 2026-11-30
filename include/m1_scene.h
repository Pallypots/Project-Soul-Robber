#ifndef M1_SCENE_H
#define M1_SCENE_H
/* The scene controller (pointer at 0x0042C8EC) for area m1. Names inferred; older files
   (m1_126.c, m1_149.c) still carry per-file copies of this type. */
#include <stdint.h>

typedef struct M1SceneLight {
    uint8_t  unk00[0x20];
    float   *xform;         /* +0x20  4x4 matrix */
} M1SceneLight;

typedef struct M1Scene {
    uint32_t flags;         /* +0x00  bit 1 / bit 2 = light switch requests (off / on) */
    int32_t  mode;          /* +0x04  1 = no light follow */
    uint8_t  unk008[0x3B0 - 0x08];
    M1SceneLight *light;    /* +0x3B0 */
} M1Scene;

extern M1Scene *m1_scene2_42C8EC;

/* The player's model data (M1Rig.bones of the player): the scene light follows a matrix in it. */
typedef struct M1PlayerModel {
    uint8_t  unk0000[0x2EC0];
    float    lightAnchor[16];   /* +0x2EC0 */
} M1PlayerModel;

#endif
