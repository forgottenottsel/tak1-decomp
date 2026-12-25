#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
extern void av1_fn_0035a5c0(f32 t, u8 *a0);
extern void av1_fn_0035a440(u8 *a0);
extern void av1_fn_0035a248(u8 *self, u32 flags);

struct Obj_34ecc8 {
    u8 pad0[0x50];
    s32 state;
    u8 pad54[0x80 - 0x54];
    s32 h; /* u8 * */
    u8 pad84[0x94 - 0x84];
    s32 cb;
    s32 cbarg;
};

void func_0034ECC8(struct Obj_34ecc8 *self) {
    u8 *h = (u8 *)PS2_PTR(self->h);

    if (h != 0) {
        if (self->cb != 0) {
            PS2_CALLFN(void, (void *, u8 *), self->cb)(PS2_PTR(self->cbarg), h);
            self->cb = 0;
        }
        av1_fn_0035a5c0(0.0f, (u8 *)PS2_PTR(self->h));
        av1_fn_0035a440((u8 *)PS2_PTR(self->h));
        if (self->h == 0) {
            self->h = 0;
        } else {
            av1_fn_0035a248((u8 *)PS2_PTR(self->h), 3);
            self->h = 0;
        }
    }
    self->state = 2;
}
