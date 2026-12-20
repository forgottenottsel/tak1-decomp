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

extern s32 av1_m2c_c1_fn_00214640(s32);
extern s32 av1_m2c_c1_fn_0038102c(void);
extern s32 av1_m2c_c1_fn_00381ae0(void);
extern s32 av1_m2c_c1_fn_003840c8(s32, s32, s32);
extern s32 av1_m2c_c1_fn_00384fd8(void);
extern s32 av1_m2c_c1_fn_00389ac0(s32);
extern s32 av1_m2c_c1_fn_00389bf0(s32, s16);
extern s32 av1_m2c_c1_g_003ea4dc;
extern u8 av1_m2c_c1_g_00381cf0[];
extern void av1_m2c_c1_fn_00381bf0(void *obj, s16 a1, s16 a2, u32 a3);

void av1_m2c_c1_00382048(void) {
    av1_m2c_c1_fn_00381ae0();
}
void av1_m2c_c1_00385278(void) {
    av1_m2c_c1_fn_0038102c();
}
void av1_m2c_c1_00385008(void) {
    av1_m2c_c1_fn_00214640(av1_m2c_c1_fn_00384fd8());
}
void av1_m2c_c1_00389ad8(void) {
    av1_m2c_c1_fn_00389ac0(av1_m2c_c1_g_003ea4dc);
}
void av1_m2c_c1_00384fd8(s32 arg0, s32 arg1) {
    av1_m2c_c1_fn_003840c8(av1_m2c_c1_g_003ea4dc, arg0, arg1);
}
void av1_m2c_c1_00381c50(void *arg0) {
    void *temp_s1;

    temp_s1 =((u8 *)(arg0)) + 0x1E4;
    (*(s32 **)((u8 *)(arg0) + (0x3C))) = (s32 *)(av1_m2c_c1_g_00381cf0);
    (*(s32 *)((u8 *)(arg0) + (0x38))) = 1;
    av1_m2c_c1_fn_00381bf0(temp_s1, 4, 0, OPENTAK_P2I(u32, arg0));
    av1_m2c_c1_fn_00381bf0(((u8 *)(arg0)) + 0x23C, 9, 1, OPENTAK_P2I(u32, arg0));
    av1_m2c_c1_fn_00381bf0(((u8 *)(arg0)) + 0x294, 0xA, 2, OPENTAK_P2I(u32, arg0));
    (*(void **)((u8 *)(arg0) + (0x1E0))) = temp_s1;
    (*(s32 *)((u8 *)(arg0) + (0x1DC))) = 3;
    (*(s32 *)((u8 *)(arg0) + (0x1D8))) = 0;
}
