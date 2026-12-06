/* Area r6c, file 17: camera focal length (0x001B74E0). Names inferred. */
#include <stdint.h>

typedef struct R6cLens17 { float focal0; float f4; float aspect8; } R6cLens17;
float m1_Tanf1A3EF0(float x);

/* 0x001B74E0: focal length for a screen width w and field of view fov
   (degrees): (w / 2 / aspect) / tan(fov / 2). */
void sub_001B74E0(R6cLens17 *l, float w, float fov)
{
    float h = w * 0.5f / l->aspect8;
    l->focal0 = h / m1_Tanf1A3EF0(fov * 0.008726644f);
}
