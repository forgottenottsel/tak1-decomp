#include "ps2_types.h"
#if !defined(__mips__)
#include <stdarg.h>
#endif

extern s32 av1_s9w11s5_g_0042a900;
extern u8 av1_s9w11s5_g_00435b18[];
extern void av1_s9w11s5_fn_00383070(void *a0, s32 a1, void *a2);
extern void av1_s9w11s5_fn_002d8620(void *a0);

void av1_s9w11s5_002174f0(s32 arg0, ...) {
#if defined(__mips__)
    register void *tmp;
    register u8 *next;
    void *ap;
    if (av1_s9w11s5_g_0042a900 == 0) {
        return;
    }
    next = (u8 *)__builtin_next_arg(arg0);
    tmp = (void *)((__builtin_args_info(0) < 8)
        ? (next - ((8 - __builtin_args_info(0)) * 8))
        : next);
    ap = tmp;
    av1_s9w11s5_fn_00383070(av1_s9w11s5_g_00435b18, arg0, ap);
    av1_s9w11s5_fn_002d8620(av1_s9w11s5_g_00435b18);
#else
    va_list ap;
    if (av1_s9w11s5_g_0042a900 == 0) {
        return;
    }
    va_start(ap, arg0);
    av1_s9w11s5_fn_00383070(av1_s9w11s5_g_00435b18, arg0, &ap);
    va_end(ap);
    av1_s9w11s5_fn_002d8620(av1_s9w11s5_g_00435b18);
#endif
}
