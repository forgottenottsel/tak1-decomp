#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    u8 pad[0x10];
    s32 f10;
} Sub102338;

typedef struct {
    u8 pad0[0x8];
    f32 pos[3];
    u8 pad14[0xc];
    s32 f20;
    u8 pad24[0x2c];
    u8 f50;
    u8 pad51[0x13];
    s32 f64; /* Sub102338 * */
    u8 pad68[0x104];
    s32 f16c;
    f32 prev_pos[3];
} Obj102338;

extern f32 av1_fn_00104b30(f32 a0);
extern u32 av1_gp_00420090;
extern u32 av1_fn_00105130(void *a0);
extern void av1_fn_00101d98(void *a0, f32 f12, u32 *a1, s32 a2, s32 a3, s32 t0);
extern void av1_fn_00102f60(void *a0, s32 a1, s32 a2, u32 *a3);
extern void av1_fn_00380e38(void *dst, s32 val, u32 len);

void av1_gp1_00102338(register Obj102338 *a0, f32 f12, u32 *a1, s32 a2) {
    s32 i;
    av1_fn_00380e38(a1, 0, 0x14);
    if (a0->f50 != 0) {
        if (av1_fn_00105130(a0) == 2 ||
            (a0->f64 != 0 && ((Sub102338 *)PS2_PTR(a0->f64))->f10 != 5) ||
            a0->f16c != 0) {
            av1_fn_00102f60(a0, 1, 0, a1);
        }
        av1_fn_00101d98(a0, f12, a1, a2, a0->f20, 6);
    }
    i = 0;
    while (i < 3) {
        if (170.0f <= av1_fn_00104b30(a0->pos[i] - a0->prev_pos[i])) {
            a0->prev_pos[i] = a0->pos[i];
            *a1 |= av1_gp_00420090;
        }
        i++;
    }
}
