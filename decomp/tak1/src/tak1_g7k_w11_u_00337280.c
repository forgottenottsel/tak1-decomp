#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
struct Vt {
    u8 pad0[0x1a8]; s16 d1a8; s16 p1aa; s32 f1ac;
    u8 pad1b0[0x08]; s16 d1b8; s16 p1ba; s32 f1bc;
};
struct List { u8 pad0[0x08]; s32 f08; s32 f0c; };
struct Obj { u8 pad0[0x10]; s32 vt; u8 pad14[0x7c]; s32 list; };
void func_00337280(struct Obj *self) {
    PS2_CALLFN(s32, (void *), ((struct Vt *)PS2_PTR(self->vt))->f1bc)((u8 *)self + ((struct Vt *)PS2_PTR(self->vt))->d1b8);
    if (self->list != 0) {
        if (((struct List *)PS2_PTR(self->list))->f0c != 0) {
            PS2_CALLFN(void, (void *, s32), ((struct Vt *)PS2_PTR(self->vt))->f1ac)((u8 *)self + ((struct Vt *)PS2_PTR(self->vt))->d1a8, ((struct List *)PS2_PTR(self->list))->f0c);
        } else {
            while (((struct List *)PS2_PTR(self->list))->f08 != 0) {
                PS2_CALLFN(void, (void *, s32), ((struct Vt *)PS2_PTR(self->vt))->f1ac)((u8 *)self + ((struct Vt *)PS2_PTR(self->vt))->d1a8, ((struct List *)PS2_PTR(self->list))->f08);
            }
        }
    }
}
