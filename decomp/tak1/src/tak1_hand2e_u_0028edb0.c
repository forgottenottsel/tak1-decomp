#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0028e648(s32 a0);
extern s32 av1_gp_00429a5c;
extern s32 av1_fn_0021ca78(s32 a0, s32 a1, s32 a2);
extern void av1_fn_0029afd8(s32 a0, s32 a1, s32 a2, s32 a3, s32 t0, s32 t1, s32 t2);
extern void av1_fn_00380e38(s32 dst, s32 val, u32 len);
extern void av1_fn_0029b158(s32 a0, s32 a1);

typedef struct {
    u16 n0;
    u16 n1;
    s32 w[5];
} S24_28edb0;

void func_0028EDB0(s32 a0) {
    s32 h;
    s32 p;
    s32 q;
    if (*(u8 *)PS2_PTR(a0 + 1) & 0x20) return;
    h = av1_fn_0028e648(a0);
    if (av1_gp_00429a5c != 0) {
        *(s32 *)PS2_PTR(a0 + 0xc) = av1_gp_00429a5c;
        av1_gp_00429a5c = 0;
        return;
    }
    if ((*(u16 *)PS2_PTR(h + 2) & 0x40) == 0) return;
    p = av1_fn_0021ca78(0x18, 0x10, 0);
    *(S24_28edb0 *)PS2_PTR(p) = *(S24_28edb0 *)PS2_PTR(*(s32 *)PS2_PTR(h + 0x2c));
    *(s32 *)PS2_PTR(a0 + 0xc) = p;
    q = av1_fn_0021ca78(*(u16 *)PS2_PTR(p) * 0xe0, 0x10, 0);
    *(s32 *)PS2_PTR(p + 0xc) = q;
    av1_fn_0029afd8(q, q, 0, p, *(s32 *)PS2_PTR(p + 4), *(s32 *)PS2_PTR(p + 4), 0);
    *(s32 *)PS2_PTR(p + 0x10) = av1_fn_0021ca78(*(u16 *)PS2_PTR(p + 2) * 8, 0x10, 0);
    av1_fn_00380e38(*(s32 *)PS2_PTR(p + 0x10), 0, *(u16 *)PS2_PTR(p + 2) * 8);
    av1_fn_0029b158(q, *(s32 *)PS2_PTR(p + 0x10));
}
