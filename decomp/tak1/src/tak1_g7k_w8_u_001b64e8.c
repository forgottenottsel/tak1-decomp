#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 g_004240D8[];
extern u8 g_00425970[];
extern u8 g_004442A8[];
extern void func_001C44F0(void *a0, s32 a1, s32 a2, s32 a3);
extern void func_001C4750(void *a0, s32 a1, s32 a2, s32 a3);
extern void func_00288230(const char *a0, ps2_u128 a1, s32 a2);
extern void func_002A2F48(const char *a0, void *a1, f32 f0, f32 f1, s32 a2, s32 a3,
                          s32 a4, s32 a5, f32 f2, f32 f3, s32 a6, s32 a7, s32 a8);
extern s32 func_002BE530(void *a0, s32 a1, const char *a2);
extern void func_002C3920(u8 *a0, s32 a1, s32 a2, void *a3, s32 a4);

static inline s32 has_form(u8 *sub, s32 form) {
    s32 ret = 0;
    if (*(s32 *)(sub + 0x318) == form || *(s32 *)(sub + 0x320) == form ||
        *(s32 *)(sub + form * 0x0c + 0x18) != 0) {
        ret = 1;
    }
    return ret;
}

void func_001B64E8(void *a0, s32 a1, void *a2) {
    u8 *self = (u8 *)a0;
    s32 form;

    (void)a1;
    form = func_002BE530(*(void **)((u8 *)a2 + 0xa4), 3, (const char *)g_00425970);
    if ((u8)has_form(*(u8 **)(self + 0x3e48), form) != 0) {
        func_001C4750(*(void **)(self + 0x3e48), form, 0, 1);
        func_002A2F48((const char *)g_004240D8, self + 0x40,
                      0.0f, 1.0f, 0, 0, 0, 0, 1.0f, 1.0f, 0, -1, 0);
        func_00288230((const char *)g_004240D8, PS2_LQ(self + 0x40), 0);
    } else {
        func_001C44F0(*(void **)(self + 0x3e48), form, 0, 1);
        func_002C3920(g_004442A8, 0x800ae, form, self, 0);
    }
}
