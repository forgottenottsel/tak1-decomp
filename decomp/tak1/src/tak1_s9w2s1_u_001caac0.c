#include "ps2_types.h"

extern void av1_s9w2s1_fn_00100240(void *self);
extern void av1_s9w2s1_fn_00100f40(void *self);
extern void av1_s9w2s1_fn_0011ecc8(void);
extern s32 av1_s9w2s1_fn_002a8ba0(u32 id);
extern s32 av1_s9w2s1_fn_00288380(u8 *a0, f32 f0);
extern void av1_s9w2s1_fn_00288480(u8 *obj);
extern void **av1_s9w2s1_fn_0021f688(u8 *a0, s32 a1, s32 a2, s32 a3, s32 t0, s32 t1, s32 t2);

extern u8 av1_s9w2s1_g_001c7ce0[];
extern u8 av1_s9w2s1_g_001c7e20[];
extern u8 av1_s9w2s1_gp_00426078;

typedef struct {
    s32 x;
    s32 y;
    s32 z;
    s32 w;
    f32 f;
} Av1S9W2S1Out;

void av1_s9w2s1_001caac0(u8 *arg0) {
    u8 *sub;
    Av1S9W2S1Out **res;

    if (av1_s9w2s1_gp_00426078 == 0) {
        sub = arg0 + 0x1050;
        av1_s9w2s1_gp_00426078 = 1;
        av1_s9w2s1_fn_00100240(sub);
        av1_s9w2s1_fn_00100f40(sub);
        av1_s9w2s1_fn_0011ecc8();

        if (*(u32 *)(*(u8 **)(arg0 + 0) + 0x42CC) != 0) {
            av1_s9w2s1_fn_002a8ba0(*(u32 *)(*(u8 **)(arg0 + 0) + 0x42CC));
        }
        if (*(u32 *)(*(u8 **)(arg0 + 0) + 0x42D0) != 0) {
            av1_s9w2s1_fn_002a8ba0(*(u32 *)(*(u8 **)(arg0 + 0) + 0x42D0));
        }

        av1_s9w2s1_fn_00288380(*(u8 **)(arg0 + 0xF60), 0.0f);
        av1_s9w2s1_fn_00288380(*(u8 **)(arg0 + 0xF64), 0.0f);
        av1_s9w2s1_fn_00288480(arg0 + 0xF7C);
        av1_s9w2s1_fn_0021f688(av1_s9w2s1_g_001c7ce0, 0, 0x1B000080, 1, 0x1000, 0xC0, 1);
        res = (Av1S9W2S1Out **)av1_s9w2s1_fn_0021f688(av1_s9w2s1_g_001c7e20, 0, 0x1B000080, 1, 0x1000, 0xC0, 0);
        (*res)->x = *(s32 *)(sub + 0x17C);
        {
            s32 y = *(s32 *)(sub + 0x180);
            (*res)->y = y;
        }
        (*res)->z = *(s32 *)(sub + 0x184);
        (*res)->w = *(s32 *)(*(u8 **)(*(u8 **)(arg0 + 0) + 0x3E48) + 0x60) - *(s32 *)(arg0 + 0x1038);
        (*res)->f = *(f32 *)(arg0 + 0xF40);
    }
}
