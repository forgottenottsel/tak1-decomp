#include "ps2_types.h"

extern void av1_fn_00380e38(void *dst, s32 val, u32 len);

struct E_00123F30 {
    u8 f0;
    u8 v;
    u8 pad[6];
};

struct O_00123F30 {
    struct E_00123F30 e[23];
    s32 fb8;
    s32 fbc;
    u8 fc0;
};

struct O_00123F30 *func_00123F30(struct O_00123F30 *o) {
    av1_fn_00380e38(o, 0, 0xb8);
    o->e[1].v = 4;
    o->e[2].v = 4;
    o->e[18].v = 6;
    o->e[14].v = 6;
    o->e[15].v = 6;
    o->e[12].v = 6;
    o->e[6].v = 30;
    o->e[8].v = 100;
    o->e[10].v = 100;
    o->fbc = 0;
    o->fc0 = 0;
    o->fb8 = 0;
    return o;
}
