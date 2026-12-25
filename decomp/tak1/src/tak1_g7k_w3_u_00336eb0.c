#include "ps2_types.h"

typedef struct {
    s16 delta;
    s16 index;
    s32 fn;
} Mfp336EB0;

extern s32 av1_fn_003436a0(const s32 *p0);
extern u8 *av1_gp_0042b8d4;
extern void av1_fn_00334ff8(void);
extern void av1_fn_00335038(void);
extern void av1_fn_00335070(s32 fn, s32 a1);
extern void av1_fn_00335098(s32 fn);

void func_00336EB0(u8 *a0) {
    u8 *obj = *(u8 **)(a0 + 0x98);
    av1_gp_0042b8d4 = a0;
    if (obj != 0) {
        if (*(s16 *)(a0 + 0xb2) != 0) {
            void (*f1)(u8 *, Mfp336EB0) = (void (*)(u8 *, Mfp336EB0))av1_fn_00335038;
            f1(obj, *(Mfp336EB0 *)(a0 + 0xb0));
        }
        if (*(s16 *)(a0 + 0xaa) != 0) {
            void (*f2)(u8 *, Mfp336EB0, s32) = (void (*)(u8 *, Mfp336EB0, s32))av1_fn_00334ff8;
            f2(*(u8 **)(a0 + 0x98), *(Mfp336EB0 *)(a0 + 0xa8), *(s32 *)(a0 + 0x9c));
        }
    } else {
        if (*(s32 *)(a0 + 0xa4) != 0) {
            av1_fn_00335098(*(s32 *)(a0 + 0xa4));
        }
        if (*(s32 *)(a0 + 0xa0) != 0) {
            av1_fn_00335070(*(s32 *)(a0 + 0xa0), *(s32 *)(a0 + 0x9c));
        }
        if (*(s32 *)(a0 + 0xb8) != 0) {
            ((void (*)(s32, s32))(*(void (**)(void))(a0 + 0xb8)))(
                *(s32 *)(a0 + 0xbc), *(s32 *)(a0 + 0x9c));
        }
    }
    av1_fn_003436a0((const s32 *)(a0 + 0x78));
    if (av1_gp_0042b8d4 == a0) {
        av1_gp_0042b8d4 = 0;
    }
}
