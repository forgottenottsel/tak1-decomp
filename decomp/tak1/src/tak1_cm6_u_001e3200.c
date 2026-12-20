#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
 extern f32 av1_g_0043f9c0[];
extern void av1_fn_001e32c0(s32 a0, s32 a1);
extern s32 av1_fn_002dcdb8(s32 a0, s32 a1);
extern s32 av1_fn_001c19a0(s32 a0, s32 a1, s32 a2, s32 a3, s32 t0, s32 t1);
typedef struct { u8 v; } B1;
static __inline__ s32 nz(s32 v) { return v != 0; }
static __inline__ u8 busy(s32 q) {
    B1 r;
    r.v = 0;
    if (*(u8 *)PS2_PTR(q + 0xfec) != 0) r.v = nz(*(u8 *)PS2_PTR(q + 0x1030));
    return r.v;
}
static __inline__ u8 on(s32 p) {
    B1 r;
    r.v = 0;
    if (p != 0) r.v = nz(*(u8 *)PS2_PTR(p + 0xdc));
    return r.v;
}

void func_001E3200(s32 a0) {
    s32 w;
    if (busy(*(s32 *)PS2_PTR(a0 + 0x9c))) return;
    w = *(s32 *)PS2_PTR(a0);
    if (on(av1_fn_002dcdb8(w, *(u8 *)PS2_PTR(w + 0x42b3)))) {
        if (*(u8 *)PS2_PTR(a0 + 0x1e3) != 0) *(f32 *)PS2_PTR(a0 + 0x1c0) = av1_g_0043f9c0[0];
        av1_fn_001e32c0(a0, 1);
    } else if (*(u8 *)PS2_PTR(*(s32 *)PS2_PTR(a0 + 0x9c) + 0xfec) != 0) {
        av1_fn_001c19a0(*(s32 *)PS2_PTR(a0), 0x1c00, 0, 0, 0, 1);
    }
}
