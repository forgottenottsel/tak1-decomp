#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0022b270(s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 av1_fn_0022b5c0(s32, s32, s32, s32, s32, s32, s32, s32, f32);
extern s32 av1_fn_0022ba38(s32, s32, s32, s32, s32, s32, s32);
extern s32 av1_fn_0022bbe8(s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 av1_fn_0022bcd8(s32, s32, s32, s32, s32, s32, s32, s32);
extern void av1_fn_0025f668(s32, s32, s32, s32);
extern s32 av1_fn_0025f850(s32, s32, s32, s32);
extern u8 av1_g_00428df8[];
extern u8 av1_g_00428e08[];
extern u8 av1_g_00428e10[];
extern u8 av1_g_00428e18[];
extern u8 av1_g_00428e28[];
extern u8 av1_g_00428e38[];
extern u8 av1_g_00428e40[];
extern u8 av1_g_00428e48[];
extern u8 av1_g_00428e50[];
extern u8 av1_g_00428e58[];
extern u8 av1_g_00428e68[];
extern u8 av1_g_00428e78[];
extern u8 av1_g_00428e88[];
extern u8 av1_g_00428e98[];
extern u8 av1_g_00428ea0[];
extern u8 av1_g_00428ea8[];
extern u8 av1_g_00428eb0[];
extern s32 av1_g_004283ac;

/* Name of one setting: `prefix` joined to the label, built in `buf`. */
#define NAME(label) av1_fn_0025f850(self, PS2_ADDR(label), prefix, PS2_ADDR(buf))
/* A plain block, not do-while: ee-gcc 2.95 weighs a loop body differently when it assigns registers.
 * Register the field at `off` of `data` with the settings store; the store is looked up again for each one. */
#define ADD(fn, label, off, ...) { \
        s32 store = av1_g_004283ac; \
        fn(store, group, NAME(label), data + (off), __VA_ARGS__); \
    }

void func_0025F1A8(s32 self, s32 group, s32 prefix, s32 data) {
    u8 buf[64];

    ADD(av1_fn_0022b270, av1_g_00428df8, 0, 0, 0, -1, 0)
    ADD(av1_fn_0022bbe8, av1_g_00428e08, 4, 31, 0, -1, 0)
    ADD(av1_fn_0022bbe8, av1_g_00428e10, 36, 31, 0, -1, 0)
    ADD(av1_fn_0022ba38, av1_g_00428e18, 68, 0, -1, 0)
    ADD(av1_fn_0022ba38, av1_g_00428e28, 69, 0, -1, 0)
    ADD(av1_fn_0022b5c0, av1_g_00428e38, 72, 0, 0, -1, 0, 1.0f)
    ADD(av1_fn_0022b5c0, av1_g_00428e40, 76, 0, 0, -1, 0, 1.0f)
    ADD(av1_fn_0022bbe8, av1_g_00428e48, 80, 31, 0, -1, 0)
    ADD(av1_fn_0022bcd8, av1_g_00428e50, 112, 0, 0, -1, 0)
    ADD(av1_fn_0022b5c0, av1_g_00428e58, 128, 0, 0, -1, 0, 1.0f)
    ADD(av1_fn_0022b5c0, av1_g_00428e68, 132, 0, 0, -1, 0, 1.0f)
    ADD(av1_fn_0022b5c0, av1_g_00428e78, 136, 0, 0, -1, 0, 1.0f)
    ADD(av1_fn_0022b5c0, av1_g_00428e88, 140, 0, 0, -1, 0, 1.0f)
    av1_fn_0025f668(self, group, NAME(av1_g_00428e98), data + 144);
    av1_fn_0025f668(self, group, NAME(av1_g_00428ea0), data + 184);
    ADD(av1_fn_0022b5c0, av1_g_00428ea8, 224, 0, 0, -1, 0, 1.0f)
    ADD(av1_fn_0022b5c0, av1_g_00428eb0, 228, 0, 0, -1, 0, 1.0f)
}
