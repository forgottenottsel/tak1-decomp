#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_gp_00421524;
extern s32 av1_fn_0021d158(s32 a0);
extern s32 av1_fn_0033f410(s32 a0);
extern s32 av1_gp_004214cc;
extern s32 av1_gp_00421528;
extern s32 av1_gp_0042152c;
extern s32 av1_gp_00421538;
extern s32 av1_gp_00421530;
extern s32 av1_gp_00421534;

#define VT_(o) (*(s32 *)PS2_PTR((o) + 0x1a0))
#define VF_(o, s) (*(s32 *)PS2_PTR(VT_(o) + (s) + 4))
#define VA_(o, s) ((o) + *(s16 *)PS2_PTR(VT_(o) + (s)))
#define vc0_(o, s) PS2_CALLFN(void, (s32), VF_(o, s))(VA_(o, s))
#define vci_(o, s, a) PS2_CALLFN(void, (s32, s32), VF_(o, s))(VA_(o, s), a)
#define vc2_(o, s, a, b) PS2_CALLFN(void, (s32, f32, f32), VF_(o, s))(VA_(o, s), a, b)
#define vc1_(o, s, a) PS2_CALLFN(void, (s32, f32), VF_(o, s))(VA_(o, s), a)
#define vc4_(o, s, a, b, c, d) PS2_CALLFN(void, (s32, f32, f32, f32, f32), VF_(o, s))(VA_(o, s), a, b, c, d)
#define vinit_(o, i) PS2_CALLFN(void, (s32, s32, s32, s32, s32, s32), VF_(o, 0x10))(VA_(o, 0x10), av1_gp_004214cc, i, 0, 1, 1)
#define NEW_(G, i) { s32 o = av1_fn_0033f410(av1_fn_0021d158(0x1b0)); s32 vt = VT_(o); s16 d = *(s16 *)PS2_PTR(vt + 0x10); s32 fn = *(s32 *)PS2_PTR(vt + 0x14); G = o; PS2_CALLFN(void, (s32, s32, s32, s32, s32, s32), fn)(o + d, av1_gp_004214cc, i, 0, 1, 1); }

void func_0011E578(void) {
    if (av1_gp_00421524 == 0) {
        NEW_(av1_gp_00421524, 0);
        vc2_(av1_gp_00421524, 0xe0, 0.5f, 0.5f);
        vc2_(av1_gp_00421524, 0xa0, 600.0f, 330.0f);
        vci_(av1_gp_00421524, 0x190, 0x1000);
        vc2_(av1_gp_00421524, 0xc0, 0.9f, 0.7f);
        vc1_(av1_gp_00421524, 0xd0, 90.0f);
        vc0_(av1_gp_00421524, 0x38);
    }
    if (av1_gp_00421528 == 0) {
        NEW_(av1_gp_00421528, 1);
        vc2_(av1_gp_00421528, 0xe0, 0.5f, 0.5f);
        vc2_(av1_gp_00421528, 0xa0, 600.0f, 330.0f);
        vci_(av1_gp_00421528, 0x190, 0xe00);
        vc4_(av1_gp_00421528, 0x290, 0.0f, 1.0f, 1.0f, 1.0f);
        vc2_(av1_gp_00421528, 0xc0, 0.9f, 0.7f);
        vc1_(av1_gp_00421528, 0xd0, 90.0f);
        vc0_(av1_gp_00421528, 0x38);
    }
    if (av1_gp_0042152c == 0) {
        NEW_(av1_gp_0042152c, 2);
        vc2_(av1_gp_0042152c, 0xe0, 0.5f, 0.5f);
        vc2_(av1_gp_0042152c, 0xa0, 600.0f, 330.0f);
        vci_(av1_gp_0042152c, 0x190, 0xf00);
        vc4_(av1_gp_0042152c, 0x290, 0.0f, 1.0f, 1.0f, 1.0f);
        vc2_(av1_gp_0042152c, 0xc0, 0.9f, 0.7f);
        vc1_(av1_gp_0042152c, 0xd0, 90.0f);
        vc0_(av1_gp_0042152c, 0x38);
    }
    if (av1_gp_00421538 == 0) {
        NEW_(av1_gp_00421538, 5);
        vc2_(av1_gp_00421538, 0xe0, 0.5f, 0.5f);
        vc2_(av1_gp_00421538, 0xa0, 599.0f, 195.0f);
        vci_(av1_gp_00421538, 0x190, 0x1000);
        vc2_(av1_gp_00421538, 0xc0, 0.7f, 0.9f);
        vc0_(av1_gp_00421538, 0x38);
    }
    if (av1_gp_00421530 == 0) {
        NEW_(av1_gp_00421530, 4);
        vc2_(av1_gp_00421530, 0xe0, 0.5f, 0.5f);
        vc2_(av1_gp_00421530, 0xa0, 586.0f, 195.0f);
        vci_(av1_gp_00421530, 0x190, 0xe00);
        vc4_(av1_gp_00421530, 0x290, 0.0f, 0.0f, 1.0f, 1.0f);
        vc2_(av1_gp_00421530, 0xc0, 0.7f, 0.9f);
        vc2_(av1_gp_00421530, 0xc8, 0.53125f, 0.625f);
        vc0_(av1_gp_00421530, 0x38);
    }
    if (av1_gp_00421534 == 0) {
        NEW_(av1_gp_00421534, 4);
        vc2_(av1_gp_00421534, 0xe0, 0.5f, 0.5f);
        vc2_(av1_gp_00421534, 0xa0, 610.0f, 194.0f);
        vci_(av1_gp_00421534, 0x190, 0xf00);
        vc4_(av1_gp_00421534, 0x290, 0.0f, 0.0f, 1.0f, 1.0f);
        vc2_(av1_gp_00421534, 0xc0, 0.7f, 0.9f);
        vc2_(av1_gp_00421534, 0xc8, 0.53125f, 0.625f);
        vc0_(av1_gp_00421534, 0x38);
    }
}
