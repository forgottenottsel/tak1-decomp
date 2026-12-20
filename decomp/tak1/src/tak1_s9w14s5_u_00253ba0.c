#include "ps2_types.h"

extern u32 av1_s9w14s5_fn_00253cc0(void);
extern void av1_s9w14s5_fn_0021f390(void *a0, void *a1);
extern void av1_s9w14s5_fn_002533e8(void *node, s32 base_off);
extern s32 av1_s9w14s5_fn_00253cd0(u8 *a0, s32 a1);
extern void av1_s9w14s5_fn_0025ac08(s32 a0, s32 a1);

struct Packed_253ba0 {
    u16 unk0;
    u16 flags;
    s32 unk4;
} __attribute__((packed));

s32 av1_s9w14s5_00253ba0(u8 *arg0, struct Packed_253ba0 *arg1, u8 **arg2, s32 *arg3) {
    s32 i;
    u8 *node;

    node = arg0 + 0x18;
    av1_s9w14s5_fn_0021f390((u8 *)(size_t)av1_s9w14s5_fn_00253cc0() + 0x38, arg0);
    for (i = 0; i < *(s32 *)(arg0 + 0xc); i++) {
        av1_s9w14s5_fn_002533e8(node, (s32)(size_t)arg0);
        node += 0x48;
    }
    *(u16 *)(arg0 + 0x10) = (u16)av1_s9w14s5_fn_00253cd0((u8 *)(size_t)av1_s9w14s5_fn_00253cc0(), *(s32 *)(arg0 + 0x10));
    av1_s9w14s5_fn_0025ac08(*(u16 *)(arg0 + 0x10), 0x10);
    *(s32 *)(arg0 + 8) = 0xffff;
    arg1->flags &= 0xfffe;
    *arg2 = arg0;
    *arg3 = arg1->unk4;
    return 1;
}
