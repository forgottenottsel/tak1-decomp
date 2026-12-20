#include "ps2_types.h"
#if !defined(__mips__)
#include <stdarg.h>
#endif

extern s32 av1_s9w13s4_gp_0042b914;
extern u8 av1_s9w13s4_g_00446210[];
extern void av1_s9w13s4_fn_00383070(void *buf, const char *fmt, void *ap);

void * av1_s9w13s4_00343040(const char *fmt, ...) {
#if defined(__mips__)
    register void *tmp;
    register u8 *next;
    void *ap;
    s32 idx;

    next = (u8 *)__builtin_next_arg(fmt);
    tmp = (void *)((__builtin_args_info(0) < 8)
        ? (next - ((8 - __builtin_args_info(0)) * 8))
        : next);
    ap = tmp;
    av1_s9w13s4_fn_00383070(av1_s9w13s4_g_00446210 + ((av1_s9w13s4_gp_0042b914 & 7) << 9), fmt, ap);
    idx = av1_s9w13s4_gp_0042b914;
    av1_s9w13s4_gp_0042b914 = idx + 1;
    return av1_s9w13s4_g_00446210 + ((idx & 7) << 9);
#else
    va_list ap;
    s32 idx;

    va_start(ap, fmt);
    av1_s9w13s4_fn_00383070(av1_s9w13s4_g_00446210 + ((av1_s9w13s4_gp_0042b914 & 7) << 9), fmt, &ap);
    va_end(ap);
    idx = av1_s9w13s4_gp_0042b914;
    av1_s9w13s4_gp_0042b914 = idx + 1;
    return av1_s9w13s4_g_00446210 + ((idx & 7) << 9);
#endif
}
