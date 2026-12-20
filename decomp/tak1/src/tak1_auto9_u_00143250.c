#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_001432c8(void *a0, const void *a1, u32 *a2);
extern char *av1_fn_0038131c(char *dst, const char *src);

struct O_00143250 {
    u8 pad00[0x10];
    s32 count;
    u8 pad14[0x14];
    u32 cur;
    u8 pad2c[0x64];
    char names[16][0x40];
};

void func_00143250(struct O_00143250 *o, const char *name) {
    u32 i;

    if (av1_fn_001432c8(o, name, &i) == 0) {
        av1_fn_0038131c(o->names[i], name);
        o->count++;
    }
    o->cur = PS2_ADDR(o->names[i]);
}
