#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u32 av1_fn_0028f368(void *a0);
extern void av1_fn_00397390(void *a0, s32 a1, s32 a2);
extern void av1_fn_0028f5e8(void *a0, s32 a1, void *a2);
extern void av1_fn_0028f398(void *self, u32 flags);

typedef struct {
    u8 b[0x50];
} Buf_290828;

void func_00290828(s32 a0, s32 a1, void *out) {
    Buf_290828 buf;
    ps2_u128 z;
    (void)a0;
    av1_fn_0028f368(&buf);
    PS2_MMI_PEXTLW_NV(z, 0, 0);
    PS2_MMI_PEXTLW_NV(z, 0, z);
    PS2_SQ(out, z);
    av1_fn_00397390(&buf, a1, 8);
    av1_fn_0028f5e8(&buf, a1, out);
    av1_fn_0028f398(&buf, 2);
}
