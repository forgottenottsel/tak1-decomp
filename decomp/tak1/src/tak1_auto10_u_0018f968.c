#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

struct Vt18F968 {
    u8 pad[0x1b0];
    s16 adj;
    u16 pad2;
    s32 fn;
};

s32 func_0018F968(u8 *self)
{
    s32 v = *(s32 *)(self + 0x264);
    u8 *p;
    struct Vt18F968 *vt;

    if (v != -1) {
        return v;
    }
    if (self[0x286] == 0 || (*(u16 *)((u8 *)PS2_PTR(*(s32 *)(self + 0xa4)) + 2) & 1) || self[0x660] != 0) {
        return 0;
    }
    p = (u8 *)PS2_PTR(*(s32 *)(self + 0x65c));
    if (p != 0 && (*(s32 *)(p + 8) & 0x40) == 0) {
        return 5;
    }
    if (self[0x590] != 0) {
        return 2;
    }
    if (*(s32 *)(self + 0x444) == 0) {
        vt = (struct Vt18F968 *)PS2_PTR(*(s32 *)(self + 0x30));
        return PS2_CALLFN(s32, (void *), vt->fn)(self + vt->adj) == 0 ? 7 : 5;
    }
    return 0;

}
