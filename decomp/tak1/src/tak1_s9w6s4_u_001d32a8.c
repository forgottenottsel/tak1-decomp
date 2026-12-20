#include "ps2_types.h"

extern void av1_s9w6s4_fn_001f2098(u8 *);
extern u8 av1_s9w6s4_g_00402d98[];
extern u8 av1_s9w6s4_g_00402e88[];
extern u8 av1_s9w6s4_g_00402ea8[];
extern u8 av1_s9w6s4_g_00402ec0[];
extern u8 av1_s9w6s4_g_004030f0[];
extern u8 av1_s9w6s4_g_004262a0[];
extern u8 av1_s9w6s4_g_004262a8[];
extern u8 av1_s9w6s4_g_004262b0[];
extern u8 av1_s9w6s4_g_004262b8[];
extern u8 av1_s9w6s4_g_004262c0[];
extern u8 av1_s9w6s4_g_004262c8[];
extern u8 av1_s9w6s4_g_004262d0[];
extern void av1_s9w6s4_fn_00380e38(void *dst, s32 val, u32 len);

struct Av1Pair8 {
    u32 a;
    u32 b;
};

static __inline__ void init_base_slot0(u8 *arg0, struct Av1Pair8 cb) {
    *(u8 **)(arg0 + 4) = av1_s9w6s4_g_00402d98;
    *(u8 **)(arg0 + 0xB8) = av1_s9w6s4_g_00402ec0;
    *(u8 **)(arg0 + 0xBC) = arg0;
    *(struct Av1Pair8 *)(arg0 + 0xC0) = cb;
}

static __inline__ void init_slot_ea8(u8 *slot, u8 *owner, struct Av1Pair8 cb) {
    *(u8 **)(slot + 0) = av1_s9w6s4_g_00402ea8;
    *(u8 **)(slot + 4) = owner;
    *(struct Av1Pair8 *)(slot + 8) = cb;
}

void * av1_s9w6s4_001d32a8(u8 *arg0) {
    u8 *temp_s1;

    av1_s9w6s4_fn_001f2098(arg0);
    temp_s1 = arg0 + 0x128;
    init_base_slot0(arg0, *(struct Av1Pair8 *)av1_s9w6s4_g_004262a0);
    init_slot_ea8(arg0 + 0xC8, arg0, *(struct Av1Pair8 *)av1_s9w6s4_g_004262a8);
    init_slot_ea8(arg0 + 0xD8, arg0, *(struct Av1Pair8 *)av1_s9w6s4_g_004262b0);
    init_slot_ea8(arg0 + 0xE8, arg0, *(struct Av1Pair8 *)av1_s9w6s4_g_004262b8);
    init_slot_ea8(arg0 + 0xF8, arg0, *(struct Av1Pair8 *)av1_s9w6s4_g_004262c0);
    init_slot_ea8(arg0 + 0x108, arg0, *(struct Av1Pair8 *)av1_s9w6s4_g_004262c8);
    init_slot_ea8(arg0 + 0x118, arg0, *(struct Av1Pair8 *)av1_s9w6s4_g_004262d0);
    (*(u8 **)(temp_s1 + 4)) = av1_s9w6s4_g_004030f0;
    (*(s8 *)(arg0 + 0x128)) = 0;
    (*(u8 **)(temp_s1 + 4)) = av1_s9w6s4_g_00402e88;
    {
        struct Av1Pair8 sp70;
        av1_s9w6s4_fn_00380e38(&sp70, 0, 8U);
        (*(s32 *)(temp_s1 + 8)) = 0;
        *(struct Av1Pair8 *)(arg0 + 0x134) = sp70;
    }
    return arg0;
}
