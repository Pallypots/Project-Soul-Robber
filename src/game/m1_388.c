/* Area m1, file 388: per-frame scene update. Names inferred. */
#include "m1_enemy.h"
#include "m1_scene.h"

extern uint8_t  m1_stats41FEC0[];
extern uint32_t m1_sceneFlags418B40;
void sub_000D4630(M1Scene *sc, int on);
void sub_001ADA40(float *d, const float *s);          /* copy matrix */
void sub_000D4940(M1Scene *sc);                       /* regargs: sc=EAX */
void m1_FadeTickD4AE0(void);
void sub_000D6240(float *xform, M1Scene *sc);
void sub_000D4C60(M1Scene *sc);                       /* regargs: sc=EAX */
void sub_000D5870(M1Scene *sc);
void sub_000CAF80(void *player);
void sub_0001D700(M1SceneLight *l);

/* 0xD6EC0: per-frame scene update: apply a pending light switch, make the scene light
   follow the player's anchor matrix, run the scene steps and the player stats tick, and
   when the player is flagged 0x10000 refresh the light and raise scene flag 1. */
void m1_SceneTick0D6EC0(void) {
    M1Rig *rig = g_playerObj->rig;
    M1Scene *sc = m1_scene2_42C8EC;
    float *xform = sc->light->xform;
    if (sc->flags & 2)
        sub_000D4630(sc, 0);
    else if (sc->flags & 4)
        sub_000D4630(sc, 1);
    sc->flags &= ~6u;
    sub_001ADA40(sc->light->xform, ((M1PlayerModel *)rig->bones)->lightAnchor);
    sub_000D4940(sc);
    m1_FadeTickD4AE0();
    if (sc->mode != 1)
        sub_000D6240(xform, sc);
    sub_000D4C60(sc);
    sub_000D5870(sc);
    sub_000CAF80(m1_stats41FEC0);
    if (g_playerObj->drawFlags & 0x10000) {
        sub_0001D700(sc->light);
        m1_sceneFlags418B40 |= 1;
    }
}
