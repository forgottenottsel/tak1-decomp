#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_gp_00427ddc;
extern s32 av1_fn_00381438(const char *s);
extern u8 av1_g_0041e8a9[];
extern s32 av1_fn_0021b0d0(s32, s32, s32, s32);
extern s32 av1_gp_00427e08;

void func_0021AD30(const char *s) {
    s32 len;
    char buf[256];
    s32 i;
    if (av1_gp_00427ddc != 0) {
        if (*s == '\\') {
            s++;
        } else if (*s == '.' && s[1] == '\\') {
            s += 2;
        }
        len = av1_fn_00381438(s);
        for (i = 0; i < len; i++) {
            if (s[i] == '/') {
                buf[i] = '\\';
            } else {
                buf[i] = __extension__({
                    s32 x_ = s[i];
                    (*(x_ + av1_g_0041e8a9) & 1) ? x_ - 'A' + 'a' : x_;
                });
            }
        }
        buf[i] = 0;
        av1_fn_0021b0d0(av1_gp_00427ddc, PS2_ADDR(buf), len, 0);
        av1_fn_0021b0d0(av1_gp_00427ddc, PS2_ADDR(&av1_gp_00427e08), 2, 0);
    }
}
