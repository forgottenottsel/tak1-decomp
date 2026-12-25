#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_fn_00345778(u8 *self);
extern f32 av1_fn_00347f08(u8 *self);
extern f32 av1_fn_00347f50(u8 *self);
extern void av1_fn_0033b3e8(u8 *arg0);

typedef struct VtblEntry {
    s16 delta;
    s16 index;
    s32 fn;
} VtblEntry;

#define VCALL(obj, off, fn_type, ...) \
    ((fn_type)PS2_CALLFN(void, (void), ((*(VtblEntry **)((u8 *)(obj) + 0x1a0))[(off) / 8].fn)))( \
        (u8 *)(obj) + (*(VtblEntry **)((u8 *)(obj) + 0x1a0))[(off) / 8].delta, ##__VA_ARGS__)

void func_0033E0C8(u8 *self) {
    u8 *p = self + 0x6100;
    s32 i;
    f32 w;
    f32 h;
    f32 y0;
    f32 bw;
    f32 bh;

    av1_fn_0033b3e8(self);
    w = av1_fn_00347f08(self + 0x1c0);
    h = av1_fn_00347f50(self + 0x1c0);
    y0 = av1_fn_00345778(self + 0x2f50);

    bw = *(f32 *)(self + 0x2c) - (w + w);
    bh = (*(f32 *)(self + 0x30) - (h + h)) - y0 * 0.8f;

    for (i = 0; i < 8; i++) {
        VCALL(p, 0xe0, void (*)(u8 *, f32, f32), 0.5f, 0.5f);
        VCALL(p, 0xa0, void (*)(u8 *, f32, f32), w + bw * 0.5f, y0 + bh * 0.5f);
        VCALL(p, 0x3f8, void (*)(u8 *, f32, f32), 0.0f, bh);
        VCALL(p, 0x3e8, void (*)(u8 *, f32), bw);
        VCALL(p, 0x3d8, void (*)(u8 *, f32), 0.5f);
        p += 0x200;
    }
}
