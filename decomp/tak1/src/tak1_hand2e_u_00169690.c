#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002be150(s32 ctx_p, s32 slot, u8 *out_is_t4);
extern s32 av1_fn_00136bf0(void);
extern s32 av1_fn_00122298(s32 a0, s32 a1);
extern s32 av1_gp_00421f38;
extern u8 av1_g_003f93f8[];
extern u8 av1_g_003f9410[];
extern u8 av1_g_003f9428[];
extern u8 av1_g_003f9440[];
extern s32 av1_fn_0013dd08(s32 a0, s8 *a1, s32 a2);
extern void av1_fn_0021d348(s32 a0);

void func_00169690(s32 a0, s32 a1) {
    u8 flag;
    s32 h = av1_fn_002be150(a0, a1, &flag);
    {
    u64 buf[8];
    s32 r = av1_fn_00122298(*(s32 *)PS2_PTR(av1_fn_00136bf0() + 0x218), h);
    if (*(s32 *)PS2_PTR(*(s32 *)PS2_PTR(av1_gp_00421f38 + 0x21c) + 4) == 0) {
        switch (r) {
        case 3:
            { u64 *src = (u64 *)av1_g_003f93f8; __builtin_memcpy(buf, src, 17); }
            break;
        case 6:
            { u64 *src = (u64 *)av1_g_003f9410; __builtin_memcpy(buf, src, 17); }
            break;
        case 12:
            { u64 *src = (u64 *)av1_g_003f9428; __builtin_memcpy(buf, src, 17); }
            break;
        case 9:
            { u64 *src = (u64 *)av1_g_003f9440; __builtin_memcpy(buf, src, 23); }
            break;
        }
    }
    av1_fn_0013dd08(av1_gp_00421f38, (s8 *)buf, 0);
    }
    if (flag != 0 && h != 0) av1_fn_0021d348(h);
}
