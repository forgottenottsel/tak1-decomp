#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_00349910(s32 camera, f32 v);
extern s32 av1_fn_00349968(s32 camera, f32 v);
extern s32 av1_fn_003499a8(s32 camera, f32 v);
extern s32 av1_g_0042b988;

#define S32AT(p, o) (*(s32 *)PS2_PTR((p) + (o)))
#define F32AT(p, o) (*(f32 *)PS2_PTR((p) + (o)))
#define U8AT(p, o) (*(u8 *)PS2_PTR((p) + (o)))

/* Next state: 3 or 4 by mode, or 4 after passing the range settings on when the flag at 0x38f9 is set. */
s32 func_00137B88(s32 self) {
    if (!U8AT(self, 0x38f9)) {
        if (S32AT(S32AT(self, 0x21c), 0x24) == 2) return 4;
    } else {
        av1_fn_00349910(av1_g_0042b988, F32AT(S32AT(self, 0x21c), 0x28));
        av1_fn_00349968(av1_g_0042b988, F32AT(S32AT(self, 0x21c), 0x2c));
        av1_fn_003499a8(av1_g_0042b988, F32AT(S32AT(self, 0x21c), 0x28) * 0.75f);
        return 4;
    }
    return 3;
}
