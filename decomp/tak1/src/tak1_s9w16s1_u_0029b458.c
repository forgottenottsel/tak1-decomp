#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_s9w16s1_g_00440c80[];
extern void *av1_s9w16s1_fn_0021ca78(s32 a0, s32 a1, s32 a2);
extern void av1_s9w16s1_fn_0021f030(void *a0, s32 a1);
extern void av1_s9w16s1_fn_0021f078(void *arg0, void *arg1, s32 arg2, s32 arg3);
extern void av1_s9w16s1_fn_00380e38(void *dst, s32 val, u32 len);

typedef struct {
    u8 pad0[0xC];
    u8 sub[0xC];
    s32 items; /* u8 * */
    u32 pad1;
    s32 count;
} LocalMgr;

s32 av1_s9w16s1_0029b458(s32 arg0) {
    s32 var_a1;
    u8 *var_v1;

    av1_s9w16s1_fn_00380e38(av1_s9w16s1_g_00440c80, 0, 0x50U);
    if (arg0 == 0) {
        return 1;
    }
    ((LocalMgr *)(void *)av1_s9w16s1_g_00440c80)->count = arg0;
    ((LocalMgr *)(void *)av1_s9w16s1_g_00440c80)->items = PS2_ADDR((u8 *)av1_s9w16s1_fn_0021ca78(arg0 * 0x50, 0x10, 0));
    av1_s9w16s1_fn_0021f030(av1_s9w16s1_g_00440c80, 4);
    av1_s9w16s1_fn_0021f078(
        av1_s9w16s1_g_00440c80,
        (u8 *)PS2_PTR(((LocalMgr *)(void *)av1_s9w16s1_g_00440c80)->items),
        ((LocalMgr *)(void *)av1_s9w16s1_g_00440c80)->count,
        0x50);
    av1_s9w16s1_fn_0021f030(av1_s9w16s1_g_00440c80 + 0xC, 4);
    var_a1 = 0;
    var_v1 = (u8 *)PS2_PTR(((LocalMgr *)(void *)av1_s9w16s1_g_00440c80)->items);
    if (((LocalMgr *)(void *)av1_s9w16s1_g_00440c80)->count > 0) {
        do {
            *(s32 *)(var_v1 + 0) = 0;
            var_a1 += 1;
            *(s16 *)(var_v1 + 0x44) = 0;
            var_v1 += 0x50;
        } while (var_a1 < ((LocalMgr *)(void *)av1_s9w16s1_g_00440c80)->count);
    }
    return 1;
}
