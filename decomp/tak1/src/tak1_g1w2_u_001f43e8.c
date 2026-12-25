#include "ps2_types.h"

extern s32 av1_fn_001be110(void *, void *, void *, void *, s32);
extern s32 av1_fn_001f2098(void);
extern u8 av1_g_0020dfd8[];
extern u8 av1_g_0020dff8[];
extern u8 av1_g_0020e018[];
extern u8 av1_g_0020e038[];
extern u8 av1_g_0020e058[];
extern u8 av1_g_003fd840[];
extern u8 av1_g_003fd858[];
extern u8 av1_g_003fd870[];
extern u8 av1_g_00403348[];
extern u8 av1_g_00403438[];
extern u8 av1_g_00426d90[];
extern u8 av1_g_00426d98[];
extern u8 av1_g_00426da0[];
extern u8 av1_g_00426db0[];

typedef struct { s32 w[2]; } pmf_001f43e8;

u8 *func_001F43E8(u8 *self) {
    pmf_001f43e8 p0, p1;
    u8 *s = self;
    u8 *vt0;
    u8 *vt1;
    av1_fn_001f2098();
    vt0 = av1_g_00403348;
    vt1 = av1_g_00403438;
    p0 = *(pmf_001f43e8 *)av1_g_00426d90;
    *(u8 **)(s + 4) = vt0;
    *(u8 **)(s + 184) = vt1;
    *(u8 **)(s + 188) = s;
    *(pmf_001f43e8 *)(s + 192) = p0;
    p1 = *(pmf_001f43e8 *)av1_g_00426d98;
    *(u8 **)(s + 200) = vt1;
    *(u8 **)(s + 204) = s;
    *(pmf_001f43e8 *)(s + 208) = p1;
    *(s32 *)(s + 220) = 0;
    av1_fn_001be110(*(void **)s, av1_g_0020dfd8, av1_g_003fd840, s, 0);
    av1_fn_001be110(*(void **)s, av1_g_0020dff8, av1_g_003fd858, s, 0);
    av1_fn_001be110(*(void **)s, av1_g_0020e018, av1_g_00426da0, s, 0);
    av1_fn_001be110(*(void **)s, av1_g_0020e038, av1_g_00426db0, s, 0);
    av1_fn_001be110(*(void **)s, av1_g_0020e058, av1_g_003fd870, s, 0);
    *(s32 *)(s + 228) = 0;
    return s;
}
