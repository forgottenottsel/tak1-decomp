#include "ps2_types.h"

extern u16 av1_s9w7s4_g_0042cfb0[];
extern u8 *av1_s9w7s4_gp_0042beac;
extern u8 av1_s9w7s4_g_0041c370[];
extern u8 av1_s9w7s4_g_0041c490[];
extern void av1_s9w7s4_fn_00362138(void);
extern void av1_s9w7s4_fn_003621d8(void);
extern void av1_s9w7s4_fn_0038d258(const char *fmt, ...);

u32 av1_s9w7s4_00361d28(void) {
    struct Elem { u32 a, b; s32 c; };
    s32 i;
    s32 idx;
    u32 sum;
    u32 val;
    u32 diff;
    u32 max_diff;
    struct Elem *cur;
    struct Elem *next;

    max_diff = 0;
    av1_s9w7s4_fn_00362138();
    if (av1_s9w7s4_gp_0042beac == 0) {
        av1_s9w7s4_fn_0038d258((const char *)av1_s9w7s4_g_0041c490);
        av1_s9w7s4_fn_0038d258((const char *)av1_s9w7s4_g_0041c370);
        av1_s9w7s4_fn_003621d8();
        return 0;
    }
    idx = 0;
    cur = (struct Elem *)av1_s9w7s4_gp_0042beac;
    for (i = 0; i < (s32)av1_s9w7s4_g_0042cfb0[0] + 1; i++) {
        next = (struct Elem *)av1_s9w7s4_gp_0042beac;
        next += cur->c;
        sum = cur->a + cur->b;
        val = next->a;
        diff = val - sum;
        if (diff > max_diff) {
            max_diff = diff;
        }
        idx = cur->c;
        cur = (struct Elem *)av1_s9w7s4_gp_0042beac;
        cur += idx;
    }
    av1_s9w7s4_fn_003621d8();
    return max_diff;
}
