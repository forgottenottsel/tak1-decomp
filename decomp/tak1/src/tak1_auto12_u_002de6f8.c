#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

#define VC0(o, off) PS2_CALLFN(s32, (s32), *(s32 *)PS2_PTR(*(s32 *)PS2_PTR(o) + (off) + 4))((o) + *(s16 *)PS2_PTR(*(s32 *)PS2_PTR(o) + (off)))

s32 func_002DE6F8(s32 self, s32 id) {
    s32 c;
    s32 r;
    if (*(s32 *)PS2_PTR(self + 0xb8) == 0) {
        return 0;
    }
    c = VC0(*(s32 *)PS2_PTR(self + 0xb8), 0x98);
    if (c != 0 && id == VC0(c, 0x30)) {
        return 0;
    }
    self = *(s32 *)PS2_PTR(self + 0xb8);
    r = VC0(self, 0x88);
    if (r == 0) {
        r = self;
    }
    return r;
}
