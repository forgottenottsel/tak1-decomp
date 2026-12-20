#include "ps2_types.h"

extern s32 av1_s9w18s1_fn_0038b350(void);
extern s32 av1_s9w18s1_g_003ea840;
extern s32 av1_s9w18s1_g_003ea844;
extern s32 av1_s9w18s1_g_003eace0;
extern s32 av1_s9w18s1_g_003eb56c;
extern u32 av1_s9w18s1_fn_0038bb30(s32 a0);
extern void av1_s9w18s1_fn_0038b4a0(s32 a0);

void av1_s9w18s1_00383618(void) {
    s32 tid;

    tid = av1_s9w18s1_fn_0038b350();
    if (av1_s9w18s1_g_003ea840 == tid) {
        av1_s9w18s1_g_003ea844 += 1;
        return;
    }
    av1_s9w18s1_fn_0038b4a0(av1_s9w18s1_g_003eb56c);
    av1_s9w18s1_g_003ea840 = tid;
    av1_s9w18s1_g_003ea844 += 1;
}
u32 av1_s9w18s1_00389d68(s32 *arg0, s32 arg1) {
    u32 res;

    av1_s9w18s1_g_003eace0 = 0;
    res = av1_s9w18s1_fn_0038bb30(arg1);
    if (res == 0xffffffffU && av1_s9w18s1_g_003eace0 != 0) {
        *arg0 = av1_s9w18s1_g_003eace0;
    }
    return res;
}
