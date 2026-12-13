/* Area r4b, file 16: cache flush helper (0x001BC6C0). Names inferred. */
#include "r4b.h"
#include <intrin.h>

/* 0x001BC6C0: write back and invalidate the CPU caches (wbinvd); called by
   the r4b_11 memory setup. On PC this is a no-op; kept for matching. */
void sub_001BC6C0(void)
{
    __wbinvd();
}
