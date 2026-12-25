#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
extern u8 av1_g_00421f08[];
extern u8 *av1_gp_00421628;
extern u8 av1_g_00420b48[];
extern u32 av1_fn_00123770(void *a0, void *a1, void *a2, s32 a3);
extern s32 av1_fn_001213e0(void *a0, s32 a1, s32 a2);

struct Vt_134040 {
    u8 pad0[0x3d8];
    s16 d3d8;
    s16 p3da;
    s32 f3dc;
};

struct Obj_134040 {
    u8 pad0[0x1a0];
    s32 vt; /* struct Vt_134040 * */
    u8 pad1a4[0xa018 - 0x1a4];
    s32 sel;
};

s32 func_00134040(struct Obj_134040 *self) {
    s32 start = self->sel;

    while (1) {
        s32 ok = 0;
        PS2_CALLFN(void, (void *), ((struct Vt_134040 *)PS2_PTR(self->vt))->f3dc)((u8 *)self + ((struct Vt_134040 *)PS2_PTR(self->vt))->d3d8);
        if (self->sel != 0x21 && self->sel != 1) {
            if (av1_fn_00123770(av1_gp_00421628 + 0x104, av1_g_00421f08, av1_g_00420b48, self->sel) != 0) {
                ok = 1;
            }
        }
        if (start == self->sel) {
            return 0;
        }
        if (av1_fn_001213e0(av1_gp_00421628, self->sel, 0) != 0 && ok) {
            self->sel = start;
            return 1;
        }
    }
}
