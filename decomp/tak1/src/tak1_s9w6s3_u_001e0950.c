#include "ps2_types.h"

extern void av1_s9w6s3_fn_001f2098(void *a0);
extern u8 av1_s9w6s3_g_00402ed8[];
extern u8 av1_s9w6s3_g_00402fc8[];
extern u8 av1_s9w6s3_g_00426598[];
extern u8 av1_s9w6s3_g_004265a0[];
extern u8 av1_s9w6s3_g_004265b0[];
extern u8 av1_s9w6s3_g_004265b8[];
extern u8 av1_s9w6s3_g_004265c8[];
extern u8 av1_s9w6s3_g_004265d0[];
extern u8 av1_s9w6s3_g_004265e0[];
extern u8 av1_s9w6s3_g_004265e8[];
extern s32 av1_s9w6s3_fn_001be138(s32 a0, s32 a1, s32 a2, s32 a3);
extern void *av1_s9w6s3_fn_00380e38(void *dst, s32 val, u32 len);

typedef struct {
    u8 data[8];
} cb8_t;

void *av1_s9w6s3_001e0950(void *arg0) {
    u8 *s = (u8 *)arg0;
    u8 *s2 = s + 0xB8;
    u8 *s3 = s + 0xC8;
    u8 *s4 = s + 0xD8;
    u8 *s5 = s + 0xE8;
    cb8_t z0;
    cb8_t z1;
    cb8_t z2;
    cb8_t z3;

    av1_s9w6s3_fn_001f2098(arg0);

    *(void **)s2 = av1_s9w6s3_g_00402fc8;
    *(void **)(s + 4) = av1_s9w6s3_g_00402ed8;
    av1_s9w6s3_fn_00380e38(&z0, 0, 8U);
    *(void **)(s2 + 4) = NULL;
    *(cb8_t *)(s2 + 8) = z0;

    *(void **)s3 = av1_s9w6s3_g_00402fc8;
    av1_s9w6s3_fn_00380e38(&z1, 0, 8U);
    *(void **)(s3 + 4) = NULL;
    *(cb8_t *)(s3 + 8) = z1;

    *(void **)s4 = av1_s9w6s3_g_00402fc8;
    av1_s9w6s3_fn_00380e38(&z2, 0, 8U);
    *(void **)(s4 + 4) = NULL;
    *(cb8_t *)(s4 + 8) = z2;

    *(void **)s5 = av1_s9w6s3_g_00402fc8;
    av1_s9w6s3_fn_00380e38(&z3, 0, 8U);
    *(void **)(s5 + 4) = NULL;
    *(cb8_t *)(s5 + 8) = z3;

    {
        cb8_t cb;
        cb = *(cb8_t *)av1_s9w6s3_g_00426598;
        *(void **)(s2 + 4) = s;
        *(cb8_t *)(s2 + 8) = cb;
    }
    av1_s9w6s3_fn_001be138(*(s32 *)s, (s32)(size_t)s2, (s32)(size_t)av1_s9w6s3_g_004265a0, 0);

    {
        cb8_t cb;
        cb = *(cb8_t *)av1_s9w6s3_g_004265b0;
        *(void **)(s3 + 4) = s;
        *(cb8_t *)(s3 + 8) = cb;
    }
    av1_s9w6s3_fn_001be138(*(s32 *)s, (s32)(size_t)s3, (s32)(size_t)av1_s9w6s3_g_004265b8, 0);

    {
        cb8_t cb;
        cb = *(cb8_t *)av1_s9w6s3_g_004265c8;
        *(void **)(s4 + 4) = s;
        *(cb8_t *)(s4 + 8) = cb;
    }
    av1_s9w6s3_fn_001be138(*(s32 *)s, (s32)(size_t)s4, (s32)(size_t)av1_s9w6s3_g_004265d0, 0);

    {
        cb8_t cb;
        cb = *(cb8_t *)av1_s9w6s3_g_004265e0;
        *(void **)(s5 + 4) = s;
        *(cb8_t *)(s5 + 8) = cb;
    }
    av1_s9w6s3_fn_001be138(*(s32 *)s, (s32)(size_t)s5, (s32)(size_t)av1_s9w6s3_g_004265e8, 0);

    return arg0;
}
