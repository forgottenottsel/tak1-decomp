#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
extern u8 av1_g_0040f010[];
extern s32 av1_gp_00428668;
extern u8 av1_g_00408e68[];
extern void av1_fn_0021d2b8(void *a0);

struct Ctl_249c00 {
    u8 pad0[0x30];
    u32 w30;
    f32 f34;
    f32 f38;
    f32 f3c;
    s32 p40;
    u8 f44;
};

struct Obj_249c00 {
    u8 pad0[0x10];
    s32 vt; /* u8 * */
    u8 pad14[0x30 - 0x14];
    s32 ctl; /* struct Ctl_249c00 * */
    u8 pad34[0x90 - 0x34];
    u8 flag;
    u8 pad91[3];
    s32 saved;
    f32 val;
};

void func_00249C00(struct Obj_249c00 *self, s32 flags) {
    struct Ctl_249c00 *c;
    void *saved;
    f32 f;

    self->vt = PS2_ADDR(av1_g_0040f010);
    if (self->flag != 0) {
        c = (struct Ctl_249c00 *)PS2_PTR(self->ctl);
        saved = PS2_PTR(self->saved);
        f = self->val;
        if (c->f44 != 0 && (void *)self == PS2_PTR(c->p40)) {
            c->p40 = PS2_ADDR(saved);
            switch (c->w30 & (u32)av1_gp_00428668) {
            case 0x10:
                c->f38 = f;
                break;
            case 0x20:
                c->f34 = f;
                break;
            case 0x30:
                c->f3c = f;
                break;
            }
        }
    }
    self->vt = PS2_ADDR(av1_g_00408e68);
    if (flags & 1) {
        av1_fn_0021d2b8(self);
    }
}
