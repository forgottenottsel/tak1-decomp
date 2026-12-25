#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_00151530(s32 slots, s32 flags);  /* slot array destructor */
extern void av1_fn_002aa0b8(s32 handle);            /* stops an effect */
extern void av1_fn_0030d8d0(s32 self, s32 flags);   /* base class destructor */
extern u8 av1_g_00400a50[];
extern u8 av1_g_00400b18[];
extern u8 av1_g_00400b38[];
extern u8 av1_g_00400be0[];

#define S32AT(p, o) (*(s32 *)PS2_PTR((p) + (o)))
/* A vtable slot holds { s16 this_delta; s16 index; s32 fn; }. */
#define VDELTA(vt, slot) (*(s16 *)PS2_PTR((vt) + (slot)))
#define VFN(vt, slot) S32AT(vt, (slot) + 4)
#define SLOT_COUNT 0x3f

static __inline__ s32 slot_at(s32 slots, u32 i) {
    return i < SLOT_COUNT ? S32AT(slots, 4 + (s32)i * 4) : 0;
}

/* Destructor: stops the running effect, detaches every type-1 slot from this object, then destroys slots and base. */
void func_00157A18(s32 self, s32 flags) {
    u32 i;

    S32AT(self, 0x1f0) = PS2_ADDR(av1_g_00400b38);
    S32AT(self, 0x218) = PS2_ADDR(av1_g_00400b18);
    S32AT(self, 0x51c) = PS2_ADDR(av1_g_00400a50);
    S32AT(self, 0x30) = PS2_ADDR(av1_g_00400be0);
    if (S32AT(self, 0x784) != 0) {
        av1_fn_002aa0b8(S32AT(self, 0x784));
        S32AT(self, 0x784) = 0;
    }
    for (i = 0; i < SLOT_COUNT; i++) {
        s32 item = slot_at(self + 0x650, i);
        if (item != 0) {
            s32 type = S32AT(item, 0);
            if (PS2_CALLFN(s32, (s32), VFN(S32AT(type, 0x60), 0x10))(type + VDELTA(S32AT(type, 0x60), 0x10)) == 1) {
                PS2_CALLFN(void, (s32, s32), VFN(S32AT(item, 0x54), 0x18))(item + VDELTA(S32AT(item, 0x54), 0x18), self);
            }
        }
    }
    av1_fn_00151530(self + 0x650, 2);
    av1_fn_0030d8d0(self, flags);
}
