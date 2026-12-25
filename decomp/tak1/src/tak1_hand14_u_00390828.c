#include "ps2_vu0_mmi.h"

#include "ps2_types.h"

extern s32 av1_fn_0038b8c0(void); /* GetMemorySize */
extern s32 av1_fn_0038b8d0(void);
extern s32 av1_fn_00390868(void);

enum { MEMORY_32_MB = 0x2000000 };

/* Sets up the TLB: the full setup on a machine with 32 MB, the kernel's own otherwise. */
s32 func_00390828(void);
s32 func_00390828(void) {
    if (av1_fn_0038b8c0() == MEMORY_32_MB) return av1_fn_00390868();
    return av1_fn_0038b8d0();
}
