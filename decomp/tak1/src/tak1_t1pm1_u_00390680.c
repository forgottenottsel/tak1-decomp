#include "ps2_types.h"

extern s32 av1_fn_0038b890(s32 a0, void *a1);

struct args_00390680 {
    s32 a;
    s32 b;
    u32 c;
};

s32 func_00390680(s32 a0, s32 a1, u16 a2) {
    struct args_00390680 buf;
    buf.a = a0;
    buf.b = a1;
    buf.c = a2;
    return av1_fn_0038b890(-6, &buf);
}
