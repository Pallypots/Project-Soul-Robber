/* Area r4e, file 25: test triangle vertex buffer (0x001AE650). Names inferred. */
#include <stdint.h>
#include <string.h>

typedef struct R4eColorVtx { float x, y, z; uint32_t color; } R4eColorVtx;   /* 16 bytes */

void *sub_001D8850(uint32_t size);              /* 0x001D8850 statically linked D3D: create vertex buffer */
void *sub_001D88A0(void *vb, uint32_t flags);   /* 0x001D88A0 statically linked D3D: lock vertex buffer */
extern void *r4e_triVb40F128;                   /* 0x0040F128 */

/* 0x001AE650: create a 48-byte vertex buffer and fill it with one coloured triangle
   (yellow top, green and red bottom corners).
   Returns 0, or E_FAIL when the buffer could not be created (E_OUTOFMEMORY inside). */
#pragma optimize("s", on)   /* size mode keeps the 48-byte copy as rep movsd */
int32_t r4e_TriVbCreate(void)
{
    R4eColorVtx volatile v[3];   /* volatile: the original builds the triangle on the stack, then copies it */
    int32_t volatile hr;   /* volatile: keeps the HRESULT sign test the original makes */
    v[0].x = 0.0f;  v[0].y = 0.5777f;   v[0].z = 0.0f; v[0].color = 0xFFFFFF00;
    v[1].x = -1.0f; v[1].y = -1.1547f; v[1].z = 0.0f; v[1].color = 0xFF00FF00;
    v[2].x = 1.0f;  v[2].y = -1.1547f; v[2].z = 0.0f; v[2].color = 0xFFFF0000;
    r4e_triVb40F128 = sub_001D8850(sizeof(v));
    hr = r4e_triVb40F128 ? 0 : (int32_t)0x8007000E;
    if (hr < 0)
        return (int32_t)0x80004005;
    memcpy(sub_001D88A0(r4e_triVb40F128, 0), (const void *)v, sizeof(v));
    return 0;
}
#pragma optimize("s", off)
