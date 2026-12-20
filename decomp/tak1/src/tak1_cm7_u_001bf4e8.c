#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
extern s32 av1_fn_002bfd28(s32 a0, s32 a1);
extern f32 av1_fn_002c1698(s32 a0);
extern s32 av1_fn_002dcdb8(s32 a0, s32 a1);
extern void av1_fn_002bf9a0(s32 n, f32 a);
typedef struct { u8 v; } B1;
static __inline__ s32 nz(s32 v) { return v != 0; }
static __inline__ u8 on(s32 p) {
    B1 r;
    r.v = 0;
    if (p != 0) r.v = nz(*(u8 *)PS2_PTR(p + 0xdc));
    return r.v;
}

void func_001BF4E8(s32 a0, s32 a1, s32 a2) {
    f32 t = t;
    if (!on(av1_fn_002bfd28(*(s32 *)PS2_PTR(*(s32 *)PS2_PTR(a0 + 0xa4) + 0xc), *(u8 *)PS2_PTR(a0 + 0x42b4)))) return;
    if (a1 != 0) {
        switch (a2) {
        case 0: t = av1_fn_002c1698(*(s32 *)PS2_PTR(a0 + 0xa4) + 0x108); break;
        case 1: t = av1_fn_002c1698(*(s32 *)PS2_PTR(a0 + 0xa4) + 0x11c); break;
        }
        if (0.5f < t) t = 1.0f - t;
        t += 1.0f;
        av1_fn_002bf9a0(av1_fn_002dcdb8(a0, *(u8 *)PS2_PTR(a0 + 0x42b4)), t);
    } else {
        av1_fn_002bf9a0(av1_fn_002dcdb8(a0, *(u8 *)PS2_PTR(a0 + 0x42b4)), 1.0f);
    }
}
