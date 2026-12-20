#include "ps2_types.h"

void *av1_s9w12s2_00220ef8(register void *a0, register s32 a1) {
    *(s32 *)((u8 *)a0 + 4) = 0;
    *(s32 *)((u8 *)a0 + 0) = 0;
    *(u8 *)((u8 *)a0 + 8) = (u8)a1;
    *(s32 *)((u8 *)a0 + 0xC) = 0;
    return a0;
}
