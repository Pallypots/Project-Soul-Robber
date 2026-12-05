/* Area r1c, file 9: packed-data unpack at 0x00031430. Names inferred. */
#include <intrin.h>
#include "r1c.h"

typedef int (*R1cBitsFill)(R1cBits *b);
void r1c_LzDecode(R1cBits *b, char mode, uint8_t *dst, uint32_t size);   /* 0x00031120 */

/* 0x00031430: read the 8-bit mode and 32-bit size from the stream. Mode 0 is stored data: copy it out
   buffer by buffer, calling fill after each (non-zero = abort, return 0). Other modes go to the LZ decoder.
   Returns the size. */
uint32_t r1c_Unpack(R1cBits *b, uint8_t *dst, R1cBitsFill fill, int32_t d18)
{
    char mode;
    uint32_t size, done, n;
    b->bit = 0;
    b->pos = 0;
    b->refill = (R1cBitsRefill)fill;
    b->d18 = d18;
    mode = (char)r1c_BitRead(b, 8);
    size = r1c_BitRead(b, 0x20);
    if (mode == 0) {
        done = 0;
        if (size == 0)
            return size;
        while (b->limit != 0) {
            n = (uint32_t)((uint8_t *)b->base - (uint8_t *)b->ptr) + b->limit;
            if (done + n > size)
                n = size - done;
            {
                uint8_t *d = dst + done;
                const uint8_t *src = (const uint8_t *)b->ptr;
                __movsd((unsigned long *)d, (const unsigned long *)src, n >> 2);
                __movsb(d + (n - (n & 3)), src + (n - (n & 3)), n & 3);   /* continue after the dword copy */
            }
            done += n;
            if (fill(b) != 0)
                return 0;
            if (done >= size)
                break;
        }
        return size;
    }
    r1c_LzDecode(b, mode, dst, size);
    return size;
}
