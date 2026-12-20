#include "ps2_types.h"

extern s32 av1_s9w6s1_fn_00190678(u8 *a0);
extern s32 av1_s9w6s1_fn_00190680(u8 *a0);
extern s32 av1_s9w6s1_fn_0031e5f0(u8 *a0, u8 *a1, s32 a2);
extern void *av1_s9w6s1_fn_002b8c28(s32 a0);

struct Av1Flags64 {
#if defined(__mips__)
    u64 b0 : 1;
    u64 b1 : 1;
    u64 b2 : 1;
    u64 b3 : 1;
#else
    unsigned int b0 : 1;
    unsigned int b1 : 1;
    unsigned int b2 : 1;
    unsigned int b3 : 1;
    unsigned int pad : 28;
    u32 pad2;
#endif
};

void av1_s9w6s1_001906c0(u8 *arg0, u8 *arg1, s32 arg2) {
    struct Av1Flags64 *flags;
    void *p;
    s32 id;

    flags = (struct Av1Flags64 *)(arg1 + 0x28);
    if (arg2 != 0) {
        *(OpenTakVec4 *)arg1 = *(OpenTakVec4 *)(arg0 + 0x670);
        *(f32 *)(arg1 + 0x10) = *(f32 *)(arg0 + 0x690);
        *(f32 *)(arg1 + 0x14) = *(f32 *)(arg0 + 0x694);
        *(s32 *)(arg1 + 0x18) = *(s32 *)(arg0 + 0x684);
        *(u8 *)(arg1 + 0x1C) = *(u8 *)(arg0 + 0x668);
        flags->b0 = *(u8 *)(arg0 + 0x660);
        flags->b1 = *(u8 *)(arg0 + 0x680);
        *(s32 *)(arg1 + 0x24) = 0;
        flags->b2 = *(u8 *)(arg0 + 0x688);
        flags->b3 = *(u8 *)(arg0 + 0x689);
        *(f32 *)(arg1 + 0x2C) = *(f32 *)(arg0 + 0x68C);
        *(f32 *)(arg1 + 0x30) = *(f32 *)(arg0 + 0x6C0);
        *(f32 *)(arg1 + 0x34) = *(f32 *)(arg0 + 0x6C4);
        *(f32 *)(arg1 + 0x38) = *(f32 *)(arg0 + 0x6C8);
        p = *(void **)(arg0 + 0x650);
        if (p != NULL) {
            *(s32 *)(arg1 + 0x24) = *(s32 *)((u8 *)p + 0x160);
        }
    } else {
        *(OpenTakVec4 *)(arg0 + 0x670) = *(OpenTakVec4 *)arg1;
        *(f32 *)(arg0 + 0x690) = *(f32 *)(arg1 + 0x10);
        *(f32 *)(arg0 + 0x694) = *(f32 *)(arg1 + 0x14);
        *(s32 *)(arg0 + 0x684) = *(s32 *)(arg1 + 0x18);
        *(u8 *)(arg0 + 0x668) = *(u8 *)(arg1 + 0x1C);
        *(u8 *)(arg0 + 0x660) = (u8)(*(u64 *)(arg1 + 0x28)) & 1;
        *(u8 *)(arg0 + 0x680) = (u8)(*(u64 *)(arg1 + 0x28) >> 1) & 1;
        *(void **)(arg0 + 0x650) = NULL;
        *(u8 *)(arg0 + 0x688) = (u8)(*(u64 *)(arg1 + 0x28) >> 2) & 1;
        *(u8 *)(arg0 + 0x689) = (u8)(*(u64 *)(arg1 + 0x28) >> 3) & 1;
        *(f32 *)(arg0 + 0x68C) = *(f32 *)(arg1 + 0x2C);
        *(f32 *)(arg0 + 0x6C0) = *(f32 *)(arg1 + 0x30);
        *(f32 *)(arg0 + 0x6C4) = *(f32 *)(arg1 + 0x34);
        *(f32 *)(arg0 + 0x6C8) = *(f32 *)(arg1 + 0x38);
        id = *(s32 *)(arg1 + 0x24);
        if (id != 0) {
            *(void **)(arg0 + 0x650) = av1_s9w6s1_fn_002b8c28(id);
        }
    }
    av1_s9w6s1_fn_0031e5f0(arg0, arg1 + av1_s9w6s1_fn_00190678(arg0), arg2);
    av1_s9w6s1_fn_00190680(arg0);
}
