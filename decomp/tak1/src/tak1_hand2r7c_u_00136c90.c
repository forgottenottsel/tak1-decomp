#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002ae118(s32 a0);
extern void av1_fn_002af738(s32 a0, s32 a1);

typedef struct { u8 pad[0x240]; s32 arr[2]; s32 n; } S_136c90;

void func_00136C90(s32 a0, s32 a1) {
    s32 i;
    for (i = 0; i < ((S_136c90 *)PS2_PTR(a0))->n; i++) {
        s32 o = av1_fn_002ae118(((S_136c90 *)PS2_PTR(a0))->arr[i]);
        if (*(s32 *)PS2_PTR(o + 0x90c) == 1) {
            av1_fn_002af738(((S_136c90 *)PS2_PTR(a0))->arr[i], a1);
        }
    }
}
