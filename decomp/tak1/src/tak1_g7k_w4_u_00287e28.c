#include "ps2_types.h"

extern s32 av1_gp_00429824;
extern u8 av1_g_00429848[];
extern u8 *av1_fn_0028d5c0(s32 a0, u8 *a1, s32 a2, s32 a3);
extern s32 av1_fn_0028e020(u8 *a0, u32 a1);
extern void av1_fn_00351698(s32 a0, s32 a1);
extern u32 av1_fn_003517f0(s32 a0, s32 a1);

typedef struct {
    u16 count;
} __attribute__((packed)) UnalignedU16;

s32 func_00287E28(s32 a0) {
    u8 *p;
    s32 item;
    u32 i;

    if (av1_gp_00429824 == 0) {
        return 0;
    }

    p = av1_fn_0028d5c0(0x600, av1_g_00429848, a0, 0);
    if (p != 0) {
        i = 0;
        if (((UnalignedU16 *)p)->count != 0) {
            do {
                item = av1_fn_0028e020(p, i);
                if (item != 0) {
                    av1_fn_00351698(av1_gp_00429824, item);
                }
                i++;
            } while (i < ((UnalignedU16 *)p)->count);
        }
    }

    p = av1_fn_0028d5c0(0x601, av1_g_00429848, a0, 0);
    if (p != 0) {
        i = 0;
        if (((UnalignedU16 *)p)->count != 0) {
            do {
                item = av1_fn_0028e020(p, i);
                if (item != 0) {
                    av1_fn_003517f0(av1_gp_00429824, item);
                }
                i++;
            } while (i < ((UnalignedU16 *)p)->count);
        }
    }

    return 1;
}
