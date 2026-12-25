#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_0023e978(s32 a0, s32 a1);

struct Rect19E9D0 {
    f32 x0;
    f32 y0;
    f32 x1;
    f32 y1;
};

struct Vt19E9D0 {
    u8 pad[0x78];
    s16 adj;
    u16 pad2;
    s32 fn;
};

static __inline__ s32 overlap(struct Rect19E9D0 *r, f32 *b)
{
    return r->x0 <= b[2] && b[0] <= r->x1 && b[1] <= r->y1 && r->y0 <= b[3];
}

void func_0019E9D0(u8 *self, f32 *box)
{
    struct Rect19E9D0 r;
    u8 *d = (u8 *)PS2_PTR(*(s32 *)(self + 0xa4));

    r.x0 = *(f32 *)(d + 0x60);
    r.y0 = *(f32 *)(d + 0x68);
    r.x1 = *(f32 *)(d + 0x6c);
    r.y1 = *(f32 *)(d + 0x74);
    if ((u8)overlap(&r, box)) {
        u8 *o = self + 0x1f0;
        struct Vt19E9D0 *vt = (struct Vt19E9D0 *)PS2_PTR(*(s32 *)o);
        av1_fn_0023e978(PS2_CALLFN(s32, (void *), vt->fn)(o + vt->adj), 4);
    }
}
