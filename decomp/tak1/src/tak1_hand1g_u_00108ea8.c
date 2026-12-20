#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_00109030(s32, f32);
extern s32 av1_fn_00109770(s32, f32);
extern s32 av1_fn_00109bb8(s32, f32);
extern s32 av1_fn_0010a6a0(s32, f32);
extern s32 av1_fn_0010a7b8(s32, f32);
extern s32 av1_fn_0010a940(s32, f32);
extern s32 av1_fn_0010ad40(s32, f32);
extern s32 av1_fn_0010ae50(s32, f32);
extern s32 av1_fn_0010af38(s32, f32);
extern s32 av1_fn_0010b0b0(s32, f32);
extern s32 av1_fn_0010b270(s32, f32);
extern void av1_fn_0010b5c8(s32);

#define W(p, o) (*(s32 *)PS2_PTR((p) + (o)))

s32 func_00108EA8(s32 a0, f32 t) {
    s32 r;
    s32 c = W(a0, 0x14);
    if (c != 0 && (W(c, 0xe4) & 0x200) == 0) {
        func_00108EA8(c, t);
    }
    W(a0, 0xe4) |= 0x200;
    switch (W(a0, 0x18)) {
    case 2: r = av1_fn_00109030(a0, t); break;
    case 3: r = av1_fn_00109770(a0, t); break;
    case 4: r = av1_fn_00109bb8(a0, t); break;
    case 5: r = av1_fn_0010a6a0(a0, t); break;
    case 6: r = av1_fn_0010a7b8(a0, t); break;
    case 7: r = av1_fn_0010a940(a0, t); break;
    case 8: r = av1_fn_0010ad40(a0, t); break;
    case 9: r = av1_fn_0010ae50(a0, t); break;
    case 10: r = av1_fn_0010af38(a0, t); break;
    case 12: r = av1_fn_0010b0b0(a0, t); break;
    case 11: r = av1_fn_0010b270(a0, t); break;
    default: return 0;
    }
    if (r == 0) {
        av1_fn_0010b5c8(a0);
    }
    return r;
}
