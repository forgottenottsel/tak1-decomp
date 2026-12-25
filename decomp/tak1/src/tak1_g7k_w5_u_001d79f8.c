#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_001c19a0(void *self, u16 ch, s32 a2, s32 a3, s32 t0, s32 useFilter);
extern void av1_fn_002dd140(void *self, s32 idx, f32 val);

struct Sub_1d79f8 {
    u8 pad0[0xc];
    s32 fc; /* f32 * */
    u8 pad10[0x514 - 0x10];
    f32 f514;
    u8 f518;
    u8 pad519[3];
    f32 f51c;
};

struct Self_1d79f8 {
    s32 obj;
    u8 pad4[0x9c - 0x4];
    s32 sub; /* struct Sub_1d79f8 * */
    u8 pada0[0xe0 - 0xa0];
    s32 fe0;
    f32 fe4;
    f32 fe8;
    f32 fx;
    f32 fy;
};

void func_001D79F8(struct Self_1d79f8 *self, f32 x, f32 y) {
    f32 ax = (x != 0.0f) ? 1.0f : 0.0f;
    s32 cx = (self->fx == 0.0f && ax != 0.0f) || (self->fx * x < 0.0f);
    f32 fcx = (f32)cx;
    f32 ay;
    s32 cy;
    f32 fcy;

    self->fx = x;
    ay = (y != 0.0f) ? 1.0f : 0.0f;
    cy = (self->fy == 0.0f && ay != 0.0f) || (self->fy * y < 0.0f);
    fcy = (f32)cy;
    self->fy = y;

    if (self->fe0 == 0) {
        if (fcx != 0.0f || fcy != 0.0f) {
            self->fe4 = 0.0f;
            av1_fn_001c19a0(PS2_PTR(self->obj), 0x100, 0, 1, 0, 1);
        }
        if (ax == 0.0f && ay == 0.0f) {
            av1_fn_001c19a0(PS2_PTR(self->obj), 0, 0, 1, 0, 1);
        }
    }

    av1_fn_002dd140(PS2_PTR(self->obj), 1, (x + 1.0f) * 0.5f);
    av1_fn_002dd140(PS2_PTR(self->obj), 2, (y + 1.0f) * 0.5f);

    {
        struct Sub_1d79f8 *sub = (struct Sub_1d79f8 *)PS2_PTR(self->sub);
        f32 vx = -(x * ((f32 *)PS2_PTR(sub->fc))[0]);
        sub->f518 = 0;
        sub->f514 = vx;
    }
    ((struct Sub_1d79f8 *)PS2_PTR(self->sub))->f51c = y * ((f32 *)PS2_PTR(((struct Sub_1d79f8 *)PS2_PTR(self->sub))->fc))[2];
}
