#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_gp_00421f38;
extern s32 av1_fn_0014e660(s32 zone, ps2_u128 pos);
extern void av1_fn_0029d018(s32 light, s32 on);

#define W_1beff8(p, o) (*(s32 *)PS2_PTR((p) + (o)))

typedef struct { u8 v; } B1_1beff8;
typedef struct { s32 pad[60]; s32 layer[4]; } Models_1beff8;
typedef struct { s32 pad[267]; s32 body[4]; } Actor_1beff8;

static __inline__ s32 layer_1beff8(s32 self, s32 i) {
    return ((Models_1beff8 *)PS2_PTR(W_1beff8(self, 0xa4)))->layer[i];
}

static __inline__ u8 outside_1beff8(s32 zone, ps2_u128 pos) {
    B1_1beff8 r;
    r.v = av1_fn_0014e660(zone, pos) ^ 1;
    return r.v;
}

/* Shows model layer i only in the right world and outside its zone; when hidden, the two lights go off. */
void func_001BEFF8(s32 self, s32 i) {
    s32 g = av1_gp_00421f38;

    W_1beff8(layer_1beff8(self, i), 0x14) = 0;
    if (W_1beff8(((Actor_1beff8 *)PS2_PTR(self))->body[W_1beff8(self, 0x32c)], 0xff4) == W_1beff8(g, 0x3914)) {
        s32 zone = W_1beff8(g, 0x2c);
        if (zone == 0 || outside_1beff8(zone, *(ps2_u128 *)PS2_PTR(self + 0x40))) {
            W_1beff8(layer_1beff8(self, i), 0x14) = 1;
        }
    }
    if (W_1beff8(layer_1beff8(self, i), 0x14) == 0) {
        if (W_1beff8(self, 0x41cc) != 0) av1_fn_0029d018(W_1beff8(self, 0x41cc), 0);
        if (W_1beff8(self, 0x41d0) != 0) av1_fn_0029d018(W_1beff8(self, 0x41d0), 0);
    }
}
