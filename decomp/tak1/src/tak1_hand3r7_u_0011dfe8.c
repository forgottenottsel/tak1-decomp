#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_gp_00421524;
extern s32 av1_gp_00421528;
extern s32 av1_gp_0042152c;
extern s32 av1_gp_00421530;
extern s32 av1_gp_00421534;
extern s32 av1_gp_00421538;

#define A8 av1_gp_00421528
#define AC av1_gp_0042152c
#define B0 av1_gp_00421530
#define B4 av1_gp_00421534

#define VT_(o) (*(s32 *)PS2_PTR((o) + 0x1a0))
#define VF_(o, s) (*(s32 *)PS2_PTR(VT_(o) + (s) + 4))
#define VA_(o, s) ((o) + *(s16 *)PS2_PTR(VT_(o) + (s)))
#define vc0_(o, s) PS2_CALLFN(void, (s32), VF_(o, s))(VA_(o, s))
#define vc1_(o, s, a) PS2_CALLFN(void, (s32, f32), VF_(o, s))(VA_(o, s), a)
#define vc2_(o, s, a, b) PS2_CALLFN(void, (s32, f32, f32), VF_(o, s))(VA_(o, s), a, b)
#define vc4_(o, s, a, b, c, d) PS2_CALLFN(void, (s32, f32, f32, f32, f32), VF_(o, s))(VA_(o, s), a, b, c, d)

void func_0011DFE8(f32 t) {
    f32 k;
    if (av1_gp_00421524 == 0 || A8 == 0 || AC == 0 || B0 == 0 || B4 == 0 || av1_gp_00421538 == 0) return;
    if (0.5f < t) {
        k = (t - 0.5f) + (t - 0.5f);
        vc4_(A8, 0x100, 1.0f, 1.0f, 1.0f, 1.0f);
        vc4_(A8, 0x290, 0.0f, 0.0f, 1.0f - k, 1.0f);
        vc2_(A8, 0xc0, 0.9f, 0.7f);
        vc2_(A8, 0xc8, 0.906f, 0.781f);
        vc1_(A8, 0xd0, 90.0f);
        vc2_(A8, 0xa0, 603.0f, 333.0f);
        vc0_(B0, 0x1a0);
        if (1.0f <= t) {
            vc0_(B4, 0x1a0);
        } else {
            vc0_(B4, 0x1b0);
        }
        vc4_(AC, 0x100, 1.0f, 1.0f, 1.0f, 1.0f);
        vc4_(AC, 0x290, 1.0f - k, 0.0f, 1.0f, 1.0f);
        vc2_(AC, 0xc0, 0.9f, 0.7f);
        vc2_(AC, 0xc8, 0.906f, 0.781f);
        vc1_(AC, 0xd0, 90.0f);
        vc2_(AC, 0xa0, 603.0f, 333.0f);
    } else {
        k = t + t;
        vc4_(AC, 0x290, 1.0f, 0.0f, 1.0f, 1.0f);
        vc2_(AC, 0xc0, 0.9f, 0.7f);
        vc2_(AC, 0xc8, 0.906f, 0.781f);
        vc1_(AC, 0xd0, 90.0f);
        vc2_(AC, 0xa0, 603.0f, 333.0f);
        if (t == 0.5f) {
            vc0_(B0, 0x1a0);
        } else {
            vc0_(B0, 0x1b0);
        }
        vc0_(B4, 0x1b0);
        vc4_(A8, 0x100, 1.0f, 1.0f, 1.0f, 1.0f);
        vc4_(A8, 0x290, 1.0f - k, 0.0f, 1.0f, 1.0f);
        vc2_(A8, 0xc0, 0.9f, 0.7f);
        vc2_(A8, 0xc8, 0.906f, 0.781f);
        vc1_(A8, 0xd0, 90.0f);
        vc2_(A8, 0xa0, 603.0f, 333.0f);
    }
    vc0_(A8, 0x38);
    vc0_(AC, 0x38);
    vc0_(B0, 0x38);
    vc0_(B4, 0x38);
}
