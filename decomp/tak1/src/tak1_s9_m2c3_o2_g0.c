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

extern s32 av1_m2c_fn_003430c8(const char *s);
extern u8 av1_m2c_g_004019c0[];
extern u8 av1_m2c_g_00401a40[];
extern u8 av1_m2c_g_00411728[];
extern u8 av1_m2c_g_00414628[];
extern u8 av1_m2c_g_004146a8[];
extern void * av1_m2c_fn_00209d08(u8 *a0);
extern void * av1_m2c_fn_002fdde8(u8 *a0);
extern void av1_m2c_fn_001be308(s32 a0, s32 a1);
extern void av1_m2c_fn_001be468(s32 a0, s32 a1);
extern void av1_m2c_fn_001be4d0(void);
extern void av1_m2c_fn_001c4338(s32 a0, s32 a1, s32 a2);
extern void av1_m2c_fn_001c43d8(s32 a0, s32 a1);
extern void av1_m2c_fn_00380c84(s32 a0, s32 a1, s32 a2);

void av1_m2c_00343108(s8 *arg0, s8 *arg1) {
    if (arg0 != NULL) {
        *arg0 = 0;
        if (arg1 != NULL) {
            av1_m2c_fn_00380c84(OPENTAK_P2I(s32, arg0), OPENTAK_P2I(s32, arg1), av1_m2c_fn_003430c8((void *)(arg1)) + 1);
        }
    }
    av1_m2c_fn_003430c8((void *)(arg0));
}
void *av1_m2c_001fe0b0(void *arg0) {
    (*(s32 *)((u8 *)(arg0) + (0))) = 0;
    (*(s32 *)((u8 *)(arg0) + (4))) = 0;
    (*(s32 **)((u8 *)(arg0) + (8))) = (s32 *)(av1_m2c_g_00411728);
    av1_m2c_fn_00209d08(((u8 *)(arg0)) + 0xC);
    (*(s32 **)((u8 *)(arg0) + (0xC))) = (s32 *)(av1_m2c_g_004019c0);
    (*(s32 **)((u8 *)(arg0) + (8))) = (s32 *)(av1_m2c_g_00401a40);
    (*(s32 *)((u8 *)(arg0) + (0x2C))) = 0;
    return arg0;
}
void *av1_m2c_002fd5c0(void *arg0) {
    (*(s32 *)((u8 *)(arg0) + (0))) = 0;
    (*(s32 *)((u8 *)(arg0) + (4))) = 0;
    (*(s32 **)((u8 *)(arg0) + (8))) = (s32 *)(av1_m2c_g_00411728);
    av1_m2c_fn_002fdde8(((u8 *)(arg0)) + 0xC);
    (*(s32 **)((u8 *)(arg0) + (0xC))) = (s32 *)(av1_m2c_g_00414628);
    (*(s32 **)((u8 *)(arg0) + (8))) = (s32 *)(av1_m2c_g_004146a8);
    (*(s32 *)((u8 *)(arg0) + (0x2C))) = 0;
    return arg0;
}
void av1_m2c_001be468(void *arg0, s32 arg1) {
    void *temp_a0;

    av1_m2c_fn_001be4d0();
    if (arg1 != 0) {
        av1_m2c_fn_001c4338(OPENTAK_P2I(s32, (*(void **)((u8 *)(arg0) + (0x3E48)))), 2, 0);
    } else {
        temp_a0 = (*(void **)((u8 *)(arg0) + (0x3E48)));
        if (((*(s32 *)((u8 *)(temp_a0) + (0x318))) ^ 2) == 0) {
            av1_m2c_fn_001c43d8(OPENTAK_P2I(s32, temp_a0), 0);
        }
    }
}
void av1_m2c_001c42c8(void *arg0) {
    s32 var_v0;
    u32 temp_a0;

    temp_a0 = (*(u32 *)((u8 *)(arg0) + (0x30)));
    if ((*(s32 *)((u8 *)(arg0) + (0x318))) == 2) {
        var_v0 = (u32) (temp_a0 + 1) < 2U;
    } else {
        var_v0 = temp_a0 < 2U;
    }
    if ((var_v0 ^ 1) & 0xFF) {
        (*(s32 *)((u8 *)(arg0) + (0x32C))) = 2;
        av1_m2c_fn_001be468((*(s32 *)((u8 *)(arg0) + (0x380))), 1);
        av1_m2c_fn_001be308((*(s32 *)((u8 *)(arg0) + (0x380))), 0);
    }
}
