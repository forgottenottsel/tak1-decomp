#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0036fa20(s32 callbacks, s32 *event);
extern s32 av1_fn_00390218(void);
extern s32 av1_fn_00390260(void);
extern void av1_fn_00373950(void *self, s32 command);
extern void av1_fn_00373980(void *self);
#define REGISTER(address) (*(volatile s32 *)PS2_PTR(address))

typedef struct { u8 pad000[0x858]; s32 callbacks; } Decoder;

/* Resets the picture decoder and starts sending it data from an address. */
void func_00370730(Decoder *self, s32 command, s32 address) {
    s32 event[8];
    event[0] = 2;
    av1_fn_0036fa20(self->callbacks, event);
    av1_fn_00373980(self);
    REGISTER(0x10002000) = 0;
    av1_fn_00373980(self);
    av1_fn_00390218();
    REGISTER(0x1000b410) = address & 0xfffffff;
    REGISTER(0x1000b420) = 4;
    REGISTER(0x1000b400) = 0x101;
    av1_fn_00390260();
    av1_fn_00373950(self, command);
    av1_fn_00373980(self);
    event[0] = 3;
    av1_fn_0036fa20(self->callbacks, event);
}
