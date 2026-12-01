/* Area r4, file 10: eased interpolation. Names inferred. */
#include <stdint.h>

float sub_001A3ED0(float a);                 /* sinf */
float sub_001A3EE0(float a);                 /* cosf */

/* 0x001B3520: blend from a to b by t shaped by the curve mode: 0 returns a; 1 linear;
   2 ease-in t^2; 3 1 - t^2; 4/7 one full sine/cosine wave mapped to 0..1; 5 sin(pi t);
   6 1 + sin(pi (t + 1)); 8/9 half cosine waves mapped to 0..1; 10..13 quarter waves
   (cos, sin, 1 - sin, 1 - cos). Other modes are linear. The mode arrives in EAX; written
   here as an ordinary parameter. */
float r4_Ease(int mode, float a, float b, float t)
{
    float x;
    switch (mode) {
    case 0:
        return a;
    case 1:
        break;
    case 2:
        t = t * t;
        break;
    case 3:
        t = 1.0f - t * t;
        break;
    case 4:
        t = (sub_001A3ED0(t * 6.283184f) + 1.0f) * 0.5f;
        break;
    case 5:
        t = sub_001A3ED0(t * 3.141592f);
        break;
    case 6:
        t = sub_001A3ED0((t + 1.0f) * 3.141592f) + 1.0f;
        break;
    case 7:
        x = t * 6.283184f;
        goto cosWave;
    case 8:
        x = t;
        goto cosPi;
    case 9:
        x = t + 1.0f;
    cosPi:
        x *= 3.141592f;
    cosWave:
        t = (sub_001A3EE0(x) + 1.0f) * 0.5f;
        break;
    case 10:
        t = sub_001A3EE0(t * 1.570796f);
        break;
    case 11:
        t = sub_001A3ED0(t * 1.570796f);
        break;
    case 12:
        t = 1.0f - sub_001A3ED0(t * 1.570796f);
        break;
    case 13:
        t = 1.0f - sub_001A3EE0(t * 1.570796f);
        break;
    }
    return (b - a) * t + a;
}
