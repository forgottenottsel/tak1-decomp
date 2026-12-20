#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

static inline s32 slot_idx(s32 a0, s32 off) { return *(s32 *)PS2_PTR(a0 + off + 0x34); }
static inline u8 slot_b1(s32 t, s32 off) { return *(u8 *)PS2_PTR(t + off + 1); }
static inline s32 nz(s32 v) { return v != 0; }
static inline s32 z(s32 v) { return v == 0; }

s64 func_00122E28(s32 a0, s32 a1, s32 a2) {
    s32 t = *(s32 *)PS2_PTR(a0);

    s64 r;
    if (t == 0) return 0;
    if (a2) return slot_b1(t, slot_idx(a0, a1 * 4) * 2);
    if (*(u8 *)PS2_PTR(a0 + a1 + 0xa0)) {
        a1 = slot_idx(a0, a1 * 4);
        r = 0;
        if (slot_b1(t, a1 * 2)) r = nz(*(u8 *)PS2_PTR(a0 + a1 + 0xbb));
        return r;
    } else {
        a1 = slot_idx(a0, a1 * 4);
        r = 0;
        if (slot_b1(t, a1 * 2)) r = z(*(u8 *)PS2_PTR(a0 + a1 + 0xbb));
        return r;
    }
}
