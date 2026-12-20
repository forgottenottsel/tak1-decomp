#include "ps2_types.h"

extern s32 av1_s9w7s2_fn_0028c0d0(void *a0);
extern s32 av1_s9w7s2_fn_0028d600(s32 a0, s32 a1, s32 a2);
extern s32 av1_s9w7s2_fn_0028ea18(void *a0, void *a1, s32 a2, s32 a3);
extern s32 av1_s9w7s2_fn_002b80f0(u8 *a0);
extern u8 av1_s9w7s2_g_0042cdb0[];
extern void *av1_s9w7s2_fn_0028e020(void *a0, u32 a1);
extern void av1_s9w7s2_fn_0028df88(void *t);

struct __attribute__((packed)) av1_s9w7s2_packed_hdr {
    u16 count;
};

struct __attribute__((packed)) av1_s9w7s2_packed_state {
    u16 unk0;
    u16 flags;
    s32 val4;
};

s32 av1_s9w7s2_0028ef10(void *arg0, void *arg1, void **arg2, s32 *arg3) {
    s32 temp_s5;
    s32 var_s4;
    u16 i;
    void *temp_v0;

    av1_s9w7s2_fn_0028df88(arg0);
    var_s4 = av1_s9w7s2_fn_0028d600(0x22, av1_s9w7s2_fn_0028c0d0(arg1), 0);
    if (var_s4 == 0) {
        var_s4 = av1_s9w7s2_fn_0028d600(0x23, av1_s9w7s2_fn_0028c0d0(arg1), 0);
        if (var_s4 == 0) {
            var_s4 = av1_s9w7s2_fn_0028d600(0x28, av1_s9w7s2_fn_0028c0d0(arg1), 0);
        }
    }
    temp_s5 = av1_s9w7s2_fn_0028d600(0x62, av1_s9w7s2_fn_0028c0d0(arg1), 0);
    for (i = 0; i < ((struct av1_s9w7s2_packed_hdr *)arg0)->count; i++) {
        temp_v0 = av1_s9w7s2_fn_0028e020(arg0, i);
        av1_s9w7s2_fn_0028ea18(temp_v0, arg0, var_s4, temp_s5);
        *(s32 *)((u8 *)temp_v0 + 0x9C) = av1_s9w7s2_fn_002b80f0(av1_s9w7s2_g_0042cdb0);
    }
    ((struct av1_s9w7s2_packed_state *)arg1)->flags &= 0xFFFE;
    *arg2 = arg0;
    *arg3 = ((struct av1_s9w7s2_packed_state *)arg1)->val4;
    return 1;
}
