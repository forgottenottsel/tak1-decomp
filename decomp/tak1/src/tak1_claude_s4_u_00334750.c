#include "ps2_types.h"

struct Vt_334750 {
    u8 pad0[0x50];
    s16 d50;
    s16 p52;
    u8 *(*f54)(void *);
};

struct Obj_334750 {
    u8 pad0[0xc];
    f32 f0c;
    u8 pad10[0x2c - 0x10];
    struct Vt_334750 *vt;
};

void func_00334750(f32 a, f32 b, struct Obj_334750 *self) {
    u8 *r = self->vt->f54(((u8 *)self) + self->vt->d50);

    if (r != 0) {
        *((f32 *)(r + 0xc)) = b;
    }
    if (r) {
        self->f0c = a;
    } else {
        self->f0c = a;
    }
}
