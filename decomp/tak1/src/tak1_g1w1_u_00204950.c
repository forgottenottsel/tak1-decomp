#include "ps2_types.h"

extern s32 av1_fn_001f2098(void);
extern u8 av1_g_00403450[];
extern u8 av1_g_00403540[];
extern u8 av1_g_00403558[];
extern u8 av1_g_004271d0[];
extern u8 av1_g_004271d8[];

typedef struct { s32 w[2]; } pmf_00204950;

u8 *func_00204950(u8 *self) {
    pmf_00204950 p0, p1;
    u8 *s = self;
    u8 *vt0;
    u8 *vt1;
    av1_fn_001f2098();
    vt0 = av1_g_00403450;
    vt1 = av1_g_00403558;
    p0 = *(pmf_00204950 *)av1_g_004271d0;
    *(u8 **)(s + 4) = vt0;
    *(u8 **)(s + 184) = vt1;
    *(u8 **)(s + 188) = s;
    *(pmf_00204950 *)(s + 192) = p0;
    p1 = *(pmf_00204950 *)av1_g_004271d8;
    *(u8 **)(s + 200) = av1_g_00403540;
    *(u8 **)(s + 204) = s;
    *(pmf_00204950 *)(s + 208) = p1;
    *(f32 *)(s + 304) = 0.5f;
    *(f32 *)(s + 308) = 0.5f;
    *(s32 *)(s + 328) = 0;
    *(s32 *)(s + 400) = 0;
    *(s8 *)(s + 455) = 0;
    *(s32 *)(s + 456) = 0;
    return s;
}
