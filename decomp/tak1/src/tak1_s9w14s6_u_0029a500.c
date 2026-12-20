#include "ps2_types.h"

extern s32 av1_s9w14s6_fn_0028c0d0(void *);
extern u8 *av1_s9w14s6_fn_0028e020(void *, u32);
extern void *av1_s9w14s6_fn_0028d600(s32, s32, s32);
extern void av1_s9w14s6_fn_0028df88(void *);
extern void av1_s9w14s6_fn_0029a610(u8 *, void *);

typedef struct __attribute__((packed)) {
    u16 f0;
} Av1PackedU16;

typedef struct __attribute__((packed)) {
    u8 pad[2];
    u16 f2;
    s32 f4;
} Av1PackedArg1;

s32 av1_s9w14s6_0029a500(void *arg0, void *arg1, void **arg2, s32 *arg3) {
    u16 i;
    void *s3;

    av1_s9w14s6_fn_0028df88(arg0);
    s3 = av1_s9w14s6_fn_0028d600(0x65, av1_s9w14s6_fn_0028c0d0(arg1), 0);
    for (i = 0; i < ((Av1PackedU16 *)arg0)->f0; i++) {
        av1_s9w14s6_fn_0029a610(av1_s9w14s6_fn_0028e020(arg0, i), s3);
    }
    ((Av1PackedArg1 *)arg1)->f2 &= 0xFFFE;
    *arg2 = arg0;
    *arg3 = ((Av1PackedArg1 *)arg1)->f4;
    return 1;
}
