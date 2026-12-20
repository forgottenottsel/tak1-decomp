#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_00381438(const char *);
extern void *av1_fn_00381908(void *, const char *, s32);
extern s32 av1_fn_002f5160(s32, void *, s32, s32);
extern u8 av1_g_00446170[];
extern u8 av1_g_0042b460[];
extern s32 av1_gp_0042ae8c;

void *func_0032BAD0(void *a0, const char *a1) {
    if (av1_fn_00381438(a1) != 0) {
        av1_fn_00381908(av1_g_00446170, a1, 0x40);
    } else {
        *(u64 *)av1_g_00446170 = *(u64 *)av1_g_0042b460;
    }
    av1_g_00446170[0x3f] = 0;
    *(s32 *)((u8 *)a0 + 0x26c) = av1_fn_002f5160(av1_gp_0042ae8c, av1_g_00446170, -1, 0x40);
    return av1_g_00446170;
}
