#include "ps2_types.h"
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
    void *p40;
    u8 f44;
};

struct Obj_249c00 {
    u8 pad0[0x10];
    u8 *vt;
    u8 pad14[0x30 - 0x14];
    struct Ctl_249c00 *ctl;
    u8 pad34[0x90 - 0x34];
    u8 flag;
    u8 pad91[3];
    void *saved;
    f32 val;
};

void func_00249C00(struct Obj_249c00 *self, s32 flags) {
    struct Ctl_249c00 *c;
    void *saved;
    f32 f;

    self->vt = av1_g_0040f010;
    if (self->flag != 0) {
        c = self->ctl;
        saved = self->saved;
        f = self->val;
        if (c->f44 != 0 && (void *)self == c->p40) {
            c->p40 = saved;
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
    self->vt = av1_g_00408e68;
    if (flags & 1) {
        av1_fn_0021d2b8(self);
    }
}
