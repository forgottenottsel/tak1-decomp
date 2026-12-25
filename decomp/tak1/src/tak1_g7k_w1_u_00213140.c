#include "ps2_types.h"

extern s32 func_003830d0(void);

struct s_213140 {
    s32 base;
    u8 pad0[0x14];
    s64 entries[0x50];
    u8 pad1[0x4];
    s8 types[0x40];
};

s32 func_00213140(s32 a0, struct s_213140 *a1) {
    while (a1->types[a0] == 2) {
        a0 = (s32)a1->entries[a0];
    }
    if (a1->types[a0] == 1) {
        return a1->base + (s32)a1->entries[a0];
    }
    return func_003830d0();
}
