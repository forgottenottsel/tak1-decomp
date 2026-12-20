#include "ee_math.h"
#include "libgcc_eh.h"
#include "ps2_types.h"

/* Tak 1 (SLUS-20519) engine & libgcc routines. */



u32 av1_aligned_buf_size(const u32 *obj) {
    u32 size = (obj[2] << 6) + 4U;
    return size + (((size ^ 0xfU) + 1U) & 0xfU);
}

void av1_set_max_float(u8 *obj, f32 val) {
    f32 *max_ptr = (f32 *)(obj + 308);
    if (*max_ptr < val) {
        *max_ptr = val;
    }
}

void av1_flag_bit2_set(u8 *obj, s32 enable) {
    u8 *flags = obj + 16;
    *flags &= (u8)~0x04U;
    if (enable != 0) {
        *flags |= 0x04U;
    }
}

void av1_flag_bit4_set(u8 *obj, s32 enable) {
    u8 *flags = obj + 16;
    *flags &= (u8)~0x10U;
    if (enable != 0) {
        *flags |= 0x10U;
    }
}
