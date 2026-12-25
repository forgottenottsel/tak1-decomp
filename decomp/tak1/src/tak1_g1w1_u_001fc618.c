#include "ps2_types.h"

extern s32 av1_fn_001f2098(void);
extern u8 av1_g_00403570[];
extern u8 av1_g_00403660[];
extern u8 av1_g_00403678[];
extern u8 av1_g_00426fa0[];
extern u8 av1_g_00426fa8[];

typedef struct { s32 w[2]; } pmf_001fc618;

u8 *func_001FC618(u8 *self) {
    pmf_001fc618 p0, p1;
    u8 *s = self;
    u8 *vt0;
    u8 *vt1;
    av1_fn_001f2098();
    vt0 = av1_g_00403570;
    vt1 = av1_g_00403678;
    p0 = *(pmf_001fc618 *)av1_g_00426fa0;
    *(u8 **)(s + 4) = vt0;
    *(u8 **)(s + 184) = vt1;
    *(u8 **)(s + 188) = s;
    *(pmf_001fc618 *)(s + 192) = p0;
    p1 = *(pmf_001fc618 *)av1_g_00426fa8;
    *(u8 **)(s + 200) = av1_g_00403660;
    *(u8 **)(s + 204) = s;
    *(pmf_001fc618 *)(s + 208) = p1;
    *(s32 *)(s + 216) = 0;
    *(s32 *)(s + 260) = 0;
    *(s32 *)(s + 304) = 0;
    return s;
}
