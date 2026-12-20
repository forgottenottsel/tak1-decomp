#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_g_00427100[];
extern void av1_fn_00203660(s32 arg0, s32 arg1);
extern void av1_fn_001feeb8(s32 a0);
extern void av1_fn_001dbb08(s32 a0);
extern s32 av1_gp_00421f38;
extern void av1_fn_001d7678(s32 a0, s32 a1);

typedef struct {
    s16 delta;
    s16 index;
    s32 fn;
} Pmf_200168;

static __inline__ void hinit_200168(s32 h, s32 owner, Pmf_200168 *tp) {
    *tp = *(Pmf_200168 *)av1_g_00427100;
    *(s32 *)PS2_PTR(h + 8) = owner;
    *(Pmf_200168 *)PS2_PTR(h + 0xc) = *tp;
}

void func_00200168(s32 a0) {
    Pmf_200168 t;
    *(u8 *)PS2_PTR(a0 + 0x530) = 0;
    hinit_200168(a0 + 0x4c8, a0, &t);
    *(s32 *)PS2_PTR(*(s32 *)PS2_PTR(a0) + 0x400) = a0 + 0x4c8;
    hinit_200168(a0 + 0x4e0, a0, &t);
    *(s32 *)PS2_PTR(*(s32 *)PS2_PTR(a0) + 0x404) = a0 + 0x4e0;
    hinit_200168(a0 + 0x4f8, a0, &t);
    *(s32 *)PS2_PTR(*(s32 *)PS2_PTR(a0) + 0x408) = a0 + 0x4f8;
    av1_fn_00203660(a0 + 8, *(s32 *)PS2_PTR(a0) + 0x2a8);
    *(f32 *)PS2_PTR(a0 + 0x5c0) = 3.0f;
    av1_fn_001feeb8(a0 + 0x70);
    av1_fn_001dbb08(a0 + 0x200);
    if (*(s32 *)PS2_PTR(*(s32 *)PS2_PTR(av1_gp_00421f38 + 0x21c) + 4) == 0xe) av1_fn_001d7678(a0 + 0x3a0, 0xe);
}
