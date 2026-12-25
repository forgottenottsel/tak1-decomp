#include "ps2_types.h"

extern s32 av1_fn_002aa0b8(u32 handle);
extern s32 av1_fn_002ad0c0(void);
extern s32 av1_fn_002b2da0(u32 a0);
extern u32 av1_g_0042d278;
extern u32 av1_gp_00421c70;
extern u32 av1_gp_00421c74;
extern u32 av1_gp_00421c78;
extern u8 *av1_gp_00421c7c;
extern u8 *av1_gp_00421c8c;
extern u8 *av1_gp_00421c90;
extern u8 *av1_gp_00421c94;
extern u8 *av1_gp_0042d254;
extern u8 av1_gp_00421c6f;
extern void av1_fn_00125190(void);
extern void av1_fn_002231d8(void);
extern void av1_fn_002a0158(void);
extern void av1_fn_002a1e38(u8 val);
extern void av1_fn_002acea0(u32 val);
extern void av1_fn_002aced8(s32 a0, s32 a1);
extern void av1_fn_002add40(void *a0);
extern void av1_fn_002aedb0(u8 val);
extern void av1_fn_002b03a0(void);
extern void av1_fn_002b2580(void *s0);
extern void av1_fn_002b2e10(u16 id);
extern void av1_fn_002bf9a0(u8 *n, f32 a);

void func_00125068(void) {
    if (av1_g_0042d278 != 0) {
        av1_fn_002b2da0(av1_g_0042d278);
        av1_g_0042d278 = 0;
    }
    av1_fn_002aced8(0, 0);
    while (av1_fn_002ad0c0() != 0) {
        av1_fn_00125190();
    }
    av1_fn_002231d8();
    av1_fn_002acea0(0);
    av1_fn_002bf9a0(av1_gp_00421c8c, 1.0f);
    av1_fn_002bf9a0(av1_gp_00421c90, 1.0f);
    av1_fn_002bf9a0(av1_gp_00421c94, 1.0f);
    av1_fn_002b2e10(1);
    av1_fn_002b2580(av1_gp_00421c7c);
    av1_fn_002b03a0();
    if (av1_gp_00421c70 != 0) {
        av1_fn_002aa0b8(av1_gp_00421c70);
    }
    av1_gp_00421c70 = 0;
    if (av1_gp_00421c74 != 0) {
        av1_fn_002aa0b8(av1_gp_00421c74);
    }
    av1_gp_00421c74 = 0;
    if (av1_gp_00421c78 != 0) {
        av1_fn_002aa0b8(av1_gp_00421c78);
    }
    av1_gp_00421c78 = 0;
    av1_fn_002a1e38(0);
    av1_fn_002add40(av1_gp_0042d254);
    av1_fn_002aedb0(0);
    av1_fn_002a0158();
    av1_gp_00421c6f = 0;
}
