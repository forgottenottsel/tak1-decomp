#include "ps2_types.h"

#ifndef OPENTAK_I2P
#if defined(__mips__)
#define OPENTAK_I2P(T, x) ((T)(x))
#define OPENTAK_P2I(T, x) ((T)(x))
#define OPENTAK_ADDR(x) (x)
#else
#define OPENTAK_I2P(T, x) ((T)(uintptr_t)(x))
#define OPENTAK_P2I(T, x) ((T)(uintptr_t)(x))
static inline u8 *opentak_addr_ptr(const void *p) { volatile uintptr_t v = (uintptr_t)p; return (u8 *)v; }
#define OPENTAK_ADDR(x) opentak_addr_ptr((const void *)(x))
#endif
#endif

extern f32 av1_m2c_c1_fn_00224a40(u8 *a0, f32 f0);
extern s32 av1_m2c_c1_fn_001c4338(void *, s32, s32);
extern s32 av1_m2c_c1_fn_001c43d8(void *, s32);
extern s32 av1_m2c_c1_fn_0021d098(s32);
extern s32 av1_m2c_c1_fn_00224250(void);
extern s32 av1_m2c_c1_fn_002bfd28(u8 *a0, s32 a1);
extern s32 av1_m2c_c1_fn_0033f410(void);
extern s32 av1_m2c_c1_fn_0033f990(void *);
extern s32 av1_m2c_c1_fn_00343b40(void *);
extern u8 * av1_m2c_c1_fn_002c3630(u8 *a0);
extern u8 av1_m2c_c1_g_00401858[];
extern u8 av1_m2c_c1_g_00404360[];
extern u8 av1_m2c_c1_g_004043a0[];
extern u8 av1_m2c_c1_g_004176f0[];
extern u8 av1_m2c_c1_g_00418f28[];
extern void * av1_m2c_c1_fn_00343398(u8 *a0);
extern void * av1_m2c_c1_fn_0034e2e0(u8 *a0, u8 *a1);
extern void *av1_m2c_c1_fn_002c03d0(s32);
extern void av1_m2c_c1_fn_00100198(void *self, u32 delete_flags);
extern void av1_m2c_c1_fn_001be388(u8 *self, s32 a1);
extern void av1_m2c_c1_fn_001f22e8(u8 *a0, f32 f0, f32 f1);
extern void av1_m2c_c1_fn_0021d2b8(void *a0);
extern void av1_m2c_c1_fn_00288480(u8 *obj);
extern void av1_m2c_c1_fn_00343ab0(u8 *a0, s32 a1);
extern void av1_m2c_c1_fn_003541c8(u8 *self);

void av1_m2c_c1_001dc5f8(u8 *arg0, f32 fparg0, f32 fparg1) {
    if ((*(u8 *)((u8 *)((*(void **)((u8 *)(arg0) + (0x9C)))) + (0xFEC))) != 0) {
        av1_m2c_c1_fn_001f22e8(arg0, fparg0, fparg1);
    }
}
void *av1_m2c_c1_00336790(void *arg0) {
    av1_m2c_c1_fn_0033f410();
    (*(s32 **)((u8 *)(arg0) + (0x1A0))) = (s32 *)(av1_m2c_c1_g_004176f0);
    av1_m2c_c1_fn_0033f990(arg0);
    return arg0;
}
void *av1_m2c_c1_00343a58(void *arg0) {
    av1_m2c_c1_fn_0033f410();
    (*(s32 **)((u8 *)(arg0) + (0x1A0))) = (s32 *)(av1_m2c_c1_g_00418f28);
    av1_m2c_c1_fn_00343398(((u8 *)(arg0)) + 0x1B4);
    av1_m2c_c1_fn_00343b40(arg0);
    (*(s32 *)((u8 *)(arg0) + (0x1E8))) = 0;
    (*(s32 *)((u8 *)(arg0) + (0x1EC))) = 0;
    (*(s32 *)((u8 *)(arg0) + (0x1F0))) = 0;
    (*(s32 *)((u8 *)(arg0) + (0x1F4))) = 0;
    (*(s32 *)((u8 *)(arg0) + (0x1F8))) = 0;
    return arg0;
}
s32 av1_m2c_c1_0028b2b8(void *arg0) {
    s32 temp_a0;
    s32 temp_v0;

    if (arg0 != NULL) {
        if ((*(u8 *)((u8 *)(arg0) + (0))) != 0x11) {
            temp_a0 = (*(s32 *)((u8 *)(arg0) + (0x2C)));
            if ((temp_a0 != 0) && (((*(u8 *)((u8 *)(arg0) + (2))) ^ 1) & 1)) {
                temp_v0 = av1_m2c_c1_fn_0021d098(temp_a0);
                (*(s32 *)((u8 *)(arg0) + (0x2C))) = 0;
                return temp_v0;
            }
        }
        /* Duplicate return node #6. Try simplifying control flow for better match */
        return 1;
    }
    return 1;
}
void av1_m2c_c1_001be308(u8 *arg0, s32 arg1) {
    void *temp_a0;
    void *temp_v1;

    av1_m2c_c1_fn_001be388(arg0, arg1);
    if (arg1 != 0) {
        if (av1_m2c_c1_fn_001c4338((*(void **)((u8 *)(arg0) + (0x3E48))), 1, 0) != 0) {
            temp_v1 = (*(void **)((u8 *)(arg0) + (0xA4)));
            (*(s32 *)((u8 *)(temp_v1) + (0x104))) = (s32) ((*(s32 *)((u8 *)(temp_v1) + (0x104))) | 0x400);
        }
    } else {
        temp_a0 = (*(void **)((u8 *)(arg0) + (0x3E48)));
        if (((*(s32 *)((u8 *)(temp_a0) + (0x318))) ^ 1) == 0) {
            av1_m2c_c1_fn_001c43d8(temp_a0, 1);
        }
    }
}
u8 *av1_m2c_c1_001b1b20(u8 *arg0) {
    av1_m2c_c1_fn_00224250();
    av1_m2c_c1_fn_002c3630(arg0 + 0x190);
    (*(s8 *)((u8 *)(arg0) + (0x1AC))) = 0;
    (*(s8 *)((u8 *)(arg0) + (0x1AD))) = 0;
    (*(s8 *)((u8 *)(arg0) + (0x1AE))) = 0;
    (*(s8 *)((u8 *)(arg0) + (0x1B0))) = 0;
    (*(s8 *)((u8 *)(arg0) + (0x1B1))) = 0;
    (*(s32 *)((u8 *)(arg0) + (0x1B4))) = 0;
    (*(s32 *)((u8 *)(arg0) + (0x1B8))) = 0;
    (*(s32 *)((u8 *)(arg0) + (0x1D0))) = 0;
    (*(s32 *)((u8 *)(arg0) + (0x1D8))) = 0;
    (*(s32 **)((u8 *)(arg0) + (0x1A8))) = (s32 *)(av1_m2c_c1_g_004043a0);
    (*(s32 **)((u8 *)(arg0) + (0xC))) = (s32 *)(av1_m2c_c1_g_00404360);
    (*(s8 *)((u8 *)(arg0) + (0x1F0))) = 1;
    (*(f32 *)((u8 *)(arg0) + (0x1BC))) = 5.0f;
    av1_m2c_c1_fn_00224a40(arg0, 0.5f);
    return arg0;
}
void av1_m2c_c1_003492e8(u8 *arg0, s32 arg1) {
    s32 var_a0;
    s32 var_s0;
    u8 **var_v0;
    void *temp_v1;

    (*(s8 *)((u8 *)(arg0) + (0x180))) = 1;
    if (arg1 != 0) {
        av1_m2c_c1_fn_0034e2e0(arg0, (u8 *)1);
    }
    av1_m2c_c1_fn_0034e2e0(arg0 + 0xC8, (u8 *)1);
    var_s0 = 0;
    if ((*(s32 *)((u8 *)((*(void **)((u8 *)(arg0) + (0x184)))) + (4))) > 0) {
        do {
            temp_v1 = (*(void **)((u8 *)(arg0) + (0x184)));
            var_a0 = var_s0;
            if (var_s0 >= 0) {
                if (var_s0 >= (*(s32 *)((u8 *)(temp_v1) + (4)))) {
                    var_v0 = NULL;
                } else {
                    goto block_8;
                }
            } else {
                var_a0 = (*(s32 *)((u8 *)(temp_v1) + (4))) - 1;
block_8:
                var_v0 = OPENTAK_I2P(u8 **, (*(s32 *)((u8 *)(temp_v1) + (0))) + (var_a0 * 4));
            }
            var_s0 += 1;
            av1_m2c_c1_fn_003541c8(*var_v0);
        } while (var_s0 < (*(s32 *)((u8 *)((*(void **)((u8 *)(arg0) + (0x184)))) + (4))));
    }
}
void av1_m2c_c1_002c0a78(u8 *arg0, s32 arg1, void *arg2) {
    s32 temp_v0;
    void *temp_v0_2;

    temp_v0 = av1_m2c_c1_fn_002bfd28(arg0, arg1 & 0xFF);
    if (temp_v0 != 0) {
        temp_v0_2 = av1_m2c_c1_fn_002c03d0(temp_v0);
        (*(f32 *)((u8 *)(arg2) + (0))) = (f32) (*(f32 *)((u8 *)(temp_v0_2) + (0)));
        (*(f32 *)((u8 *)(arg2) + (4))) = (f32) (*(f32 *)((u8 *)(temp_v0_2) + (4)));
        (*(f32 *)((u8 *)(arg2) + (8))) = (f32) (*(f32 *)((u8 *)(temp_v0_2) + (8)));
        (*(f32 *)((u8 *)(arg2) + (0xC))) = (f32) (*(f32 *)((u8 *)(temp_v0_2) + (0xC)));
        (*(f32 *)((u8 *)(arg2) + (0x10))) = (f32) (*(f32 *)((u8 *)(temp_v0_2) + (0x10)));
        (*(f32 *)((u8 *)(arg2) + (0x14))) = (f32) (*(f32 *)((u8 *)(temp_v0_2) + (0x14)));
        (*(f32 *)((u8 *)(arg2) + (0x18))) = (f32) (*(f32 *)((u8 *)(temp_v0_2) + (0x18)));
        (*(f32 *)((u8 *)(arg2) + (0x1C))) = (f32) (*(f32 *)((u8 *)(temp_v0_2) + (0x1C)));
        (*(f32 *)((u8 *)(arg2) + (0x20))) = (f32) (*(f32 *)((u8 *)(temp_v0_2) + (0x20)));
        (*(f32 *)((u8 *)(arg2) + (0x24))) = (f32) (*(f32 *)((u8 *)(temp_v0_2) + (0x24)));
        (*(f32 *)((u8 *)(arg2) + (0x28))) = (f32) (*(f32 *)((u8 *)(temp_v0_2) + (0x28)));
        (*(f32 *)((u8 *)(arg2) + (0x2C))) = (f32) (*(f32 *)((u8 *)(temp_v0_2) + (0x2C)));
        (*(f32 *)((u8 *)(arg2) + (0x30))) = (f32) (*(f32 *)((u8 *)(temp_v0_2) + (0x30)));
        (*(f32 *)((u8 *)(arg2) + (0x34))) = (f32) (*(f32 *)((u8 *)(temp_v0_2) + (0x34)));
        (*(f32 *)((u8 *)(arg2) + (0x38))) = (f32) (*(f32 *)((u8 *)(temp_v0_2) + (0x38)));
        (*(f32 *)((u8 *)(arg2) + (0x3C))) = (f32) (*(f32 *)((u8 *)(temp_v0_2) + (0x3C)));
    }
}
void av1_m2c_c1_001c93f0(void *arg0, s32 arg1) {
    (*(s32 **)((u8 *)(arg0) + (4))) = (s32 *)(av1_m2c_c1_g_00401858);
    av1_m2c_c1_fn_00288480(((u8 *)(arg0)) + 0xF74);
    av1_m2c_c1_fn_00288480(((u8 *)(arg0)) + 0xF78);
    av1_m2c_c1_fn_00288480(((u8 *)(arg0)) + 0xF60);
    av1_m2c_c1_fn_00288480(((u8 *)(arg0)) + 0xF64);
    av1_m2c_c1_fn_00288480(((u8 *)(arg0)) + 0xF6C);
    av1_m2c_c1_fn_00288480(((u8 *)(arg0)) + 0xF70);
    av1_m2c_c1_fn_00288480(((u8 *)(arg0)) + 0xF68);
    av1_m2c_c1_fn_00288480(((u8 *)(arg0)) + 0xF7C);
    av1_m2c_c1_fn_00100198(((u8 *)(arg0)) + 0x1050, 2U);
    av1_m2c_c1_fn_00343ab0(((u8 *)(arg0)) + 0xD40, 2);
    av1_m2c_c1_fn_00343ab0(((u8 *)(arg0)) + 0xB40, 2);
    av1_m2c_c1_fn_00343ab0(((u8 *)(arg0)) + 0x940, 2);
    av1_m2c_c1_fn_00343ab0(((u8 *)(arg0)) + 0x740, 2);
    av1_m2c_c1_fn_00343ab0(((u8 *)(arg0)) + 0x540, 2);
    av1_m2c_c1_fn_00343ab0(((u8 *)(arg0)) + 0x340, 2);
    av1_m2c_c1_fn_00343ab0(((u8 *)(arg0)) + 0x140, 2);
    if (arg1 & 1) {
        av1_m2c_c1_fn_0021d2b8(arg0);
    }
}
