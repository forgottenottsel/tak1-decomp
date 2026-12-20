#include "ps2_types.h"

extern s32 av1_s9w13s4_fn_0022af58(s32 self, const void *key);
extern s32 av1_s9w13s4_g_004283ac;
extern void * av1_s9w13s4_fn_0022ad28(void *a0, void *a1, void *a2);
extern void av1_s9w13s4_fn_0022a950(s32 a0, void *a1);
extern void av1_s9w13s4_fn_0025eaa8(void *arg0, void *arg1, void *arg2);
extern void av1_s9w13s4_fn_0025f798(void *a0, void *a1, const void *s, void *dst);

s32 av1_s9w13s4_0025e460(void *a0, void *a1, void *a2, void *a3) {
    char buf[256];
    s32 ret;

    av1_s9w13s4_fn_0025eaa8(a0, a2, a3);
    av1_s9w13s4_fn_0025f798(a0, a1, a2, buf);
    av1_s9w13s4_fn_0022ad28((void *)(size_t)av1_s9w13s4_g_004283ac, a2, buf);
    ret = av1_s9w13s4_fn_0022af58(av1_s9w13s4_g_004283ac, a2);
    av1_s9w13s4_fn_0022a950(av1_s9w13s4_g_004283ac, a2);
    return ret;
}
