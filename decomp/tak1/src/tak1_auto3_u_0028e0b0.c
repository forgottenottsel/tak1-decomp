#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
extern s32 av1_g_00444360;
extern u8 av1_g_00429a40[];
extern s32 av1_fn_0028d5c0(s32 a0, const void *a1, s32 a2, s32 a3);
typedef struct {
    u16 v;
} __attribute__((packed)) Av1L3U16p28e0b0;
s32 func_0028E0B0(void) {
    s32 n = 0;
    u8 *p = (u8 *)PS2_PTR(av1_fn_0028d5c0(0x60, av1_g_00429a40, av1_g_00444360, 0));
    if (p != NULL) {
        n = ((Av1L3U16p28e0b0 *)p)->v * 4;
    }
    return n + (((n ^ 0xf) + 1) & 0xf);
}
