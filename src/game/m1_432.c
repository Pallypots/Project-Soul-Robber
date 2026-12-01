/* Area m1, file 432: pick the next waypoint on the 6-node ring. Names inferred. */
#include <stdint.h>
#include "m1_enemy.h"
#include "m1_path.h"

extern M1PathNode2 m1_pathA31A3B0[6];
float r4_DistanceXZ(const float *a, const float *b);
int   sub_001C7EE1(void);                       /* rand */
int   sub_00145800(int lo, int hi);             /* random in [lo, hi] */
void  r4e_VecSub4(float *d, const float *a, const float *b);
void  r4e_VecNormalize3(float *out, const float *in);
float sub_001AD9D0(const float *a, const float *b);   /* dot */

/* 0x00115000: find the node nearest the actor; then one time in four take a random link of it
   (up to 10 tries, else the first link); otherwise take the link pointing most away from the
   player (smallest dot product of the flat directions). Stores the nearest and next nodes.
   ai arrives in EAX; written here as an ordinary parameter. */
void m1_PathPickRing115000(M1PathAi *ai, M1Actor *o)
{
    M1PathState *q = ai->st;
    const float *p = o->pos;
    M1PathNode2 *n;
    float best, d, toPlayer[4], toNode[4];
    int i, k, from, next, idx;
    best = 3.4028235e38f;
    from = -1;
    for (i = 0; i < 6; i++) {
        d = r4_DistanceXZ(p, m1_pathA31A3B0[i].pos);
        if (best > d) {
            best = d;
            from = i;
        }
    }
    if (from == -1) for (;;) ;
    n = &m1_pathA31A3B0[from];
    next = -1;
    best = 1.0f;
    if ((sub_001C7EE1() & 3) == 0) {
        for (i = 0; i < 10; i++) {
            k = sub_00145800(0, 1);
            if (n->link[k] != -1) {
                next = n->link[k];
                if (next != -1) goto done;
                break;
            }
        }
        next = n->link[0];
    } else {
        r4e_VecSub4(toPlayer, g_playerObj->pos, p);
        toPlayer[1] = 0.0f;
        r4e_VecNormalize3(toPlayer, toPlayer);
        for (i = 0; i < 2; i++) {
            idx = n->link[i];
            if (idx != -1) {
                r4e_VecSub4(toNode, m1_pathA31A3B0[idx].pos, p);
                toNode[1] = 0.0f;
                r4e_VecNormalize3(toNode, toNode);
                d = sub_001AD9D0(toPlayer, toNode);
                if (best >= d) {
                    best = d;
                    next = idx;
                }
            }
        }
    }
    if (next == -1) for (;;) ;
done:
    q->to40 = next;
    q->from3C = from;
}

extern M1PathNode4 m1_pathB31C618[8];

/* 0x0012E190: the same pick on the 8-node map at 0x31C618 with four links per node (random
   link 0..3); hangs if the state's bit 0 is set. ai arrives in EAX; written here as an
   ordinary parameter. */
void m1_PathPickMap12E190(M1PathAi8 *ai, M1Actor *o)
{
    M1PathState8 *q = ai->st;
    const float *p;
    M1PathNode4 *n;
    float best, d, toPlayer[4], toNode[4];
    int i, k, from, next, idx;
    if (q->flagsC & 1) for (;;) ;
    best = 3.4028235e38f;
    from = -1;
    p = o->pos;
    for (i = 0; i < 8; i++) {
        d = r4_DistanceXZ(p, m1_pathB31C618[i].pos);
        if (best > d) {
            best = d;
            from = i;
        }
    }
    if (from == -1) for (;;) ;
    n = &m1_pathB31C618[from];
    next = -1;
    best = 1.0f;
    if ((sub_001C7EE1() & 3) == 0) {
        for (i = 0; i < 10; i++) {
            k = sub_00145800(0, 3);
            if (n->link[k] != -1) {
                next = n->link[k];
                if (next != -1) goto done;
                break;
            }
        }
        next = n->link[0];
    } else {
        r4e_VecSub4(toPlayer, g_playerObj->pos, p);
        toPlayer[1] = 0.0f;
        r4e_VecNormalize3(toPlayer, toPlayer);
        for (i = 0; i < 4; i++) {
            idx = n->link[i];
            if (idx != -1) {
                r4e_VecSub4(toNode, m1_pathB31C618[idx].pos, p);
                toNode[1] = 0.0f;
                r4e_VecNormalize3(toNode, toNode);
                d = sub_001AD9D0(toPlayer, toNode);
                if (d <= best) {
                    best = d;
                    next = idx;
                }
            }
        }
    }
    if (next == -1) for (;;) ;
done:
    q->to178 = next;
    q->from174 = from;
}
