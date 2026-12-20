#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct __attribute__((packed)) {
    u16 f0;
} PackedU16_29b2b8;

typedef struct __attribute__((packed)) {
    u8 pad[2];
    u16 f2;
    u32 f4;
} PackedArg1_29b2b8;

extern void *av1_fn_0028c0d0(void *a0);
extern void *av1_fn_0028d600(s32 a0, void *a1, s32 a2);
extern void av1_fn_0028df88(void *t);
extern void *av1_fn_0028e020(void *a0, s32 a1);
extern s32 av1_fn_00299d18(void *obj, void *a1, void *a2);

s32 func_0029B2B8(void *arg0, void *arg1, void **arg2, u32 *arg3) {
    s32 i;
    void *s2;

    s2 = av1_fn_0028d600(0x68, av1_fn_0028c0d0(arg1), 0);
    if (s2 == NULL) {
        return 0;
    }
    av1_fn_0028df88(arg0);
    for (i = 0; i < ((PackedU16_29b2b8 *)arg0)->f0; i++) {
        av1_fn_00299d18(av1_fn_0028e020(arg0, i), s2, arg0);
    }
    ((PackedArg1_29b2b8 *)arg1)->f2 &= 0xFFFE;
    *arg2 = arg0;
    *arg3 = ((PackedArg1_29b2b8 *)arg1)->f4;
    return 1;
}
