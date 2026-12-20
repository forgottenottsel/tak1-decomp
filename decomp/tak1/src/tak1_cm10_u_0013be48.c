#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
typedef struct { u8 v; } B1;
extern s32 av1_g_0042a8fc;
extern s32 av1_gp_00421628;
extern u8 av1_gp_00421634;
extern u8 av1_gp_00421635;
extern u8 av1_g_00422318[];
extern s32 av1_fn_0010d060(s32 a0, const char *name, s32 a2, s32 a3, s32 t0);
extern s32 av1_fn_0010f988(s32 a0);
extern void av1_fn_00136e80(s32 a0, u32 a1);
extern s32 av1_fn_0012e1d8(void);
static __inline__ s32 is1(u8 v) { return v == 1; }
static __inline__ u8 chk(s32 p, s32 o) {
    B1 r;
    r.v = 0;
    if (*(u8 *)PS2_PTR(p + o) == 0) r.v = is1(*(u8 *)PS2_PTR(p + o + 1));
    return r.v;
}
#define VG(x) PS2_CALLFN(s32, (s32, s32), *(s32 *)PS2_PTR(*(s32 *)PS2_PTR(av1_g_0042a8fc) + 0x2c))( \
    av1_g_0042a8fc + *(s16 *)PS2_PTR(*(s32 *)PS2_PTR(av1_g_0042a8fc) + 0x28), (x))
#define V1A0(o, off) PS2_CALLFN(void, (s32), *(s32 *)PS2_PTR(*(s32 *)PS2_PTR((o) + 0x1a0) + (off) + 4))( \
    (o) + *(s16 *)PS2_PTR(*(s32 *)PS2_PTR((o) + 0x1a0) + (off)))
#define ST(a0) (*(s32 *)PS2_PTR((a0) + 0x21c))

void func_0013BE48(s32 a0) {
    s32 x;
    u32 i;
    if (VG(1)) {
        if (chk(VG(1), 0x1c)) {
            av1_fn_0010d060(*(s32 *)PS2_PTR(av1_gp_00421628 + 0x51dc), (const char *)av1_g_00422318, 1, 0, 1);
        }
    }
    x = *(s32 *)PS2_PTR(a0 + 0x38d8);
    V1A0(x, 0x388);
    if (VG(0) && (u32)(*(s32 *)PS2_PTR(ST(a0) + 0x20) - 1) < 2) {
        if (av1_gp_00421634 == 0 && av1_gp_00421635 == 0) {
            if (av1_fn_0010f988(-1)) {
                *(s32 *)PS2_PTR(ST(a0) + 0x20) = 2;
                av1_fn_00136e80(a0, 0);
                x = av1_fn_0012e1d8();
                if (x != 0) V1A0(x, 0x3e8);
            }
            if (*(s32 *)PS2_PTR(ST(a0) + 0x20) == 1) av1_fn_00136e80(a0, 0);
        } else if (*(s32 *)PS2_PTR(ST(a0) + 0x20) == 1) {
            av1_fn_00136e80(a0, 0);
            if (av1_gp_00421634 != 0 || av1_gp_00421635 != 0) *(s32 *)PS2_PTR(ST(a0) + 0x20) = 2;
            x = av1_fn_0012e1d8();
            if (x != 0) V1A0(x, 0x3e8);
        }
    }
    if (*(s32 *)PS2_PTR(ST(a0) + 0x20) >= 5) {
        i = 0;
        while (i < *(u32 *)PS2_PTR(ST(a0) + 0x10)) VG(i++);
    }
}
