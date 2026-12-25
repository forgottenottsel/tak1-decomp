#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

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

typedef struct {
    u8 pad0[0xF0];
    s32 unkF0[4];
    u8 pad1[0x174 - 0x100];
    s32 unk174; /* u8 * */
} A4Struct;

extern u32 av1_s9w1s3_gp_0042ab6c;
extern u8 av1_s9w1s3_g_004143e8[];
extern u8 av1_s9w1s3_g_004442a8[];
extern void av1_s9w1s3_fn_0021d098(void *a0);
extern void av1_s9w1s3_fn_0021d2b8(u8 *a0);
extern void av1_s9w1s3_fn_002b8610(void *a0, s32 a1);
extern void av1_s9w1s3_fn_002c23d0(u8 *a0);
extern void av1_s9w1s3_fn_002c3b48(u8 *obj, void *a1, void *a2, void *a3);
extern void av1_s9w1s3_fn_002db418(u8 *self, s32 flags);
extern void av1_s9w1s3_fn_002dc720(u8 *self);
extern void av1_s9w1s3_fn_002de8e8(u8 *self, s32 flags);
extern void av1_s9w1s3_fn_002df300(u8 *a0);

void av1_s9w1s3_002dc2c0(u8 *arg0, s32 arg1) {
    u32 temp_v0;
    s32 var_s0;
    u8 *temp_a0;
    A4Struct *temp_a0_2;

    *(u8 **)(arg0 + 0x30) = av1_s9w1s3_g_004143e8;
    temp_a0 = *(u8 **)(arg0 + 0xBC);
    if (temp_a0 != NULL) {
        av1_s9w1s3_fn_002db418(temp_a0, 3);
    }
    av1_s9w1s3_fn_002c23d0((u8 *)PS2_PTR((*(A4Struct **)(arg0 + 0xA4))->unk174));
    for (var_s0 = 0; var_s0 < 4; var_s0++) {
        temp_a0_2 = *(A4Struct **)(arg0 + 0xA4);
        if (temp_a0_2->unkF0[var_s0] != 0) {
            av1_s9w1s3_fn_002b8610(temp_a0_2, var_s0);
        }
    }
    av1_s9w1s3_fn_002dc720(arg0);
    av1_s9w1s3_fn_002df300(arg0);
    temp_v0 = *(u32 *)(arg0 + 0x16C);
    if (temp_v0 != 0) {
        av1_s9w1s3_fn_002c3b48(av1_s9w1s3_g_004442a8, OPENTAK_I2P(void *, (temp_v0 | av1_s9w1s3_gp_0042ab6c)), NULL, arg0);
    }
    av1_s9w1s3_fn_0021d098(*(A4Struct **)(arg0 + 0xA4));
    av1_s9w1s3_fn_002de8e8(arg0 + 0xE4, 2);
    av1_s9w1s3_fn_002de8e8(arg0 + 0xC4, 2);
    if (arg1 & 1) {
        av1_s9w1s3_fn_0021d2b8(arg0);
    }
}
