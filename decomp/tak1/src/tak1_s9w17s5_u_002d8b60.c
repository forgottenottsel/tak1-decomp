#include "ps2_types.h"

extern u16 av1_s9w17s5_g_0042a9d8;
extern u8 av1_s9w17s5_g_0042a9e0[];
extern s32 av1_s9w17s5_fn_00381438(const char *s);
extern void av1_s9w17s5_fn_00380ef8(char *dst, const char *src);
extern void av1_s9w17s5_fn_0038131c(char *dst, const char *src);
extern u8 * av1_s9w17s5_fn_002867a0(u8 *a0, s32 a1, s32 a2);
extern s32 av1_s9w17s5_fn_00286af8(u8 *p0);
extern void av1_s9w17s5_fn_00286a30(u8 *obj);
extern void av1_s9w17s5_fn_00286720(u8 *a0, s32 a1);
extern s32 av1_s9w17s5_fn_0036dc70(void);

typedef struct S9W17S5Copy9 {
    u8 b[9];
} S9W17S5Copy9;

s32 av1_s9w17s5_002d8b60(u8 *a0, const char *a1, const char *a2, s32 a3) {
    u8 *s0;
    u8 *v0;
    u32 i;

    if ((u32)av1_s9w17s5_fn_00381438(a2) >= 0x16U) {
        return 0xb;
    }
    if ((u32)av1_s9w17s5_fn_00381438(a1) >= 0x1fU) {
        return 0xb;
    }
    *(u16 *)(a0 + 0x24) = av1_s9w17s5_g_0042a9d8;
    s0 = a0 + 0x5b;
    av1_s9w17s5_fn_00380ef8((char *)(a0 + 0x24), a2);
    av1_s9w17s5_fn_0038131c((char *)(a0 + 0x3b), a2);
    av1_s9w17s5_fn_0038131c((char *)s0, a1);
    *(u8 **)(a0 + 0x18) = s0;
    *(S9W17S5Copy9 *)(a0 + 0x7b) = *(const S9W17S5Copy9 *)av1_s9w17s5_g_0042a9e0;
    *(u8 **)(a0 + 0x14) = a0 + 0x7b;
    v0 = av1_s9w17s5_fn_002867a0(*(u8 **)(a0 + 0x18), 0, 0);
    *(s32 *)(a0 + 0x10) = av1_s9w17s5_fn_00286af8(v0);
    av1_s9w17s5_fn_00286a30(v0);
    if (v0 != NULL) {
        av1_s9w17s5_fn_00286720(v0, 3);
    }
    for (i = 0U; i < 2U; i++) {
        *(s32 *)(a0 + 0x1c + i * 4U) = 0xd;
    }
    *(s32 *)(a0 + 4) = a3;
    if (av1_s9w17s5_fn_0036dc70() != 0) {
        *(s32 *)(a0 + 0x1c) = 0xc;
        return 0xc;
    }
    *a0 = 1;
    return 0;
}
