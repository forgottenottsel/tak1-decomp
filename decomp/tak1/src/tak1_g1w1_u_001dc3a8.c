#include "ps2_types.h"

extern s32 av1_fn_001f2098(void);
extern u8 av1_g_00402c78[];
extern u8 av1_g_00402d68[];
extern u8 av1_g_00402d80[];
extern u8 av1_g_00426530[];
extern u8 av1_g_00426538[];

typedef struct { s32 w[2]; } pmf_001dc3a8;

u8 *func_001DC3A8(u8 *self) {
    pmf_001dc3a8 p0, p1;
    u8 *s = self;
    u8 *vt0;
    u8 *vt1;
    av1_fn_001f2098();
    vt0 = av1_g_00402c78;
    vt1 = av1_g_00402d80;
    p0 = *(pmf_001dc3a8 *)av1_g_00426530;
    *(u8 **)(s + 4) = vt0;
    *(u8 **)(s + 184) = vt1;
    *(u8 **)(s + 188) = s;
    *(pmf_001dc3a8 *)(s + 192) = p0;
    p1 = *(pmf_001dc3a8 *)av1_g_00426538;
    *(u8 **)(s + 200) = av1_g_00402d68;
    *(u8 **)(s + 204) = s;
    *(pmf_001dc3a8 *)(s + 208) = p1;
    return s;
}
