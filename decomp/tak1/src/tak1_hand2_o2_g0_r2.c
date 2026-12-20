#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0018cca8(s32);
extern s32 av1_fn_0018ccb0(s32);
extern s32 av1_fn_001f56d0(s32);
extern s32 av1_fn_001f5710();
extern s32 av1_fn_002b8ec8(s32, s32);
extern s32 av1_fn_002b9348(s32, s32, s32);
extern s32 av1_fn_002b9518(s32, s32);
extern s32 av1_fn_002b9540(s32, s32);
extern s32 av1_fn_002c3a80(s32, s32, s32, s32, s32);
extern s32 av1_fn_002fef68(s32, s32, s32, s32);
extern u8 av1_g_004442a8[];
extern void av1_fn_001f2348(s32, f32, f32, f32);
extern void av1_fn_00334238(s32, s32);
extern void av1_fn_003402f0(s32, f32, f32);

void func_0018CCF0(s32 a0, s32 a1, s32 a2) {
    if (a2 != 0) {
        *(s32 *)PS2_PTR(a1) = av1_fn_002b8ec8(a0 + 32, a1 + av1_fn_0018cca8(a0));
    } else {
        s32 r = -2;
        s32 h = av1_fn_002b9518(a0 + 32, 3);
        if (h != -1) {
            r = av1_fn_002fef68(a0 + 32, h, 0, 0);
        }
        if (r == -2) {
            av1_fn_002b9348(a0 + 32, a1 + av1_fn_0018cca8(a0), *(s32 *)PS2_PTR(a1));
        }
        h = av1_fn_002b9540(a0 + 32, 3);
        if (h != -1) {
            av1_fn_002fef68(a0 + 32, h, 0, 1);
        }
    }
    av1_fn_0018ccb0(a0);
}
void func_00334868(s32 a0, f32 key) {
    s32 n = *(s32 *)PS2_PTR(a0 + 32);
    for (;;) { if (n == 0) return; if (*(f32 *)PS2_PTR(n + 8) == key) break; n = *(s32 *)PS2_PTR(n + 4); }
    if (*(s32 *)PS2_PTR(a0 + 32) == n) *(s32 *)PS2_PTR(a0 + 32) = *(s32 *)PS2_PTR(n + 4);
    if (*(s32 *)PS2_PTR(a0 + 20) == n) *(s32 *)PS2_PTR(a0 + 20) = *(s32 *)PS2_PTR(a0 + 32);
    if (*(s32 *)PS2_PTR(a0 + 24) == n) *(s32 *)PS2_PTR(a0 + 24) = *(s32 *)PS2_PTR(a0 + 32);
    av1_fn_00334238(n, 3);
}
