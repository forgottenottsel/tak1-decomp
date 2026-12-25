#include "ps2_types.h"

extern s32 av1_fn_0021a890(void *a0, s32 *a1, s32 a2);
extern s32 av1_fn_002c72c8(const u8 *a0, s32 a1);
extern u32 av1_fn_002c7398(const u8 *p);
extern u8 av1_g_00441200[];
extern void av1_fn_0021ca38(s32 a0);
extern s32 av1_fn_0021ca78(u32 a0, s32 a1, s32 a2);
extern const u8 *av1_fn_00287450(void *a0);

typedef struct State_0028DA08 {
    u8 pad00[0x14];
    s32 buf;
    s32 out_buf;
    s32 out_size;
    u8 pad20[0x74];
    s32 err;
} State_0028DA08;

s32 func_0028DA08(void *a0) {
    s32 size;
    const u8 *handle;

    ((State_0028DA08 *)av1_g_00441200)->buf = 0;
    av1_fn_0021ca38(1);
    handle = av1_fn_00287450(a0);
    if (handle != 0) {
        size = (s32)av1_fn_002c7398(handle);
        ((State_0028DA08 *)av1_g_00441200)->buf = av1_fn_0021ca78((u32)size, 0x10, 0);
        av1_fn_0021ca38(0);
        av1_fn_002c72c8(handle, ((State_0028DA08 *)av1_g_00441200)->buf);
        ((State_0028DA08 *)av1_g_00441200)->err = 0;
    } else {
        ((State_0028DA08 *)av1_g_00441200)->buf = av1_fn_0021a890(a0, &size, 0);
    }
    av1_fn_0021ca38(0);
    if (size == 0) {
        ((State_0028DA08 *)av1_g_00441200)->err = 2;
        return 0;
    }
    if (((State_0028DA08 *)av1_g_00441200)->buf == 0) {
        ((State_0028DA08 *)av1_g_00441200)->err = 1;
        return 0;
    }
    ((State_0028DA08 *)av1_g_00441200)->out_buf = ((State_0028DA08 *)av1_g_00441200)->buf;
    ((State_0028DA08 *)av1_g_00441200)->out_size = size;
    return 1;
}
