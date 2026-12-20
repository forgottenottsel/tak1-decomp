#include "ps2_types.h"

struct Av1Color4 {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
};

struct Av1Color4 av1_s9w13s2_00284100(void *a0, void *a1) {
    struct Av1Color4 tmp;
    struct Av1Color4 ret;

    (void)a0;
    tmp.r = *(u8 *)((u8 *)a1 + 0);
    tmp.g = *(u8 *)((u8 *)a1 + 4);
    tmp.b = *(u8 *)((u8 *)a1 + 8);
    tmp.a = *(u8 *)((u8 *)a1 + 12);
    ret = tmp;
    return ret;
}
