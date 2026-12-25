#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_001524d8(const void *a0);
extern s32 av1_g_0042c6f0;

struct Vt18E4B8 { u8 pad[0x168]; s16 adj; u16 pad16a; s32 fn; };
struct Obj18E4B8 { u8 pad[0x30]; s32 vt; };
void func_0018E4B8(u8 *self)
{
    self[0x660] = 0;
    *(s32 *)(self + 0x65c) = 0;
    *(s32 *)(self + 0x66c) = 0;
    if (*(s32 *)(self + 0x654) != 0) {
        struct Vt18E4B8 *vt = (struct Vt18E4B8 *)PS2_PTR(((struct Obj18E4B8 *)self)->vt);
        PS2_CALLFN(s32, (void *), vt->fn)(self + vt->adj);
        *(s32 *)(self + 0x268) = av1_fn_001524d8(self + 0x224);
    }
    {
        f32 k = 0.65f;
        PS2_ZERO_QWORD(self + 0x6b0);
        *(f32 *)(self + 0x69c) = k;
    }
    *(s32 *)(self + 0x650) = 0;
    *(s32 *)(self + 0x698) = 0;
    self[0x6a0] = 0;
    self[0x6cc] = 0;
    *(s32 *)(self + 0x10) |= av1_g_0042c6f0;
}
