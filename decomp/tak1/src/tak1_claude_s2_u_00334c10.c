#include "ps2_types.h"
extern struct Obj_334c10 *av1_gp_0042b8a4;

struct Vt_334c10 {
    u8 pad0[0x18];
    s16 d18;
    s16 p1a;
    void (*f1c)(void *, f32);
    u8 pad20[0xf8 - 0x20];
    s16 df8;
    s16 pfa;
    s32 (*ffc)(void *);
};

struct Obj_334c10 {
    u8 pad0[0x10];
    u8 b10;
    u8 pad11[0x1c - 0x11];
    struct Obj_334c10 *link;
    s32 f20;
    u8 pad24[0x2c - 0x24];
    struct Vt_334c10 *vt;
};

void func_00334C10(struct Obj_334c10 *self, s32 flag) {
    u8 b;
    struct Obj_334c10 *old;

    if (self->f20 != 0) {
        if (self->vt->ffc((u8 *)self + self->vt->df8) != 0) {
            old = av1_gp_0042b8a4;
            self->link = old;
            av1_gp_0042b8a4 = self;
            if (old == self) {
                return;
            }
        }
        b = self->b10 & 0xfd;
        self->b10 = b | 1;
        if (flag != 0) {
            self->b10 = b | 3;
        }
        self->vt->f1c((u8 *)self + self->vt->d18, 0.0f);
    }
}
