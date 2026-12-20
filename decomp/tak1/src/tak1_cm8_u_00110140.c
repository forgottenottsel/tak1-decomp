#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
typedef struct { u8 v; } B1;
extern u8 av1_g_0042ca68[];
extern s32 av1_g_0042a8fc[];
extern s32 av1_fn_0010f650(s32 a0);
extern s32 av1_fn_0010f6c0(s32 a0);
extern s32 av1_fn_0010f730(s32 a0);
extern s32 av1_fn_0010f7a0(s32 a0);
static __inline__ s32 is1(u8 v) { return v == 1; }
static __inline__ u8 chk(s32 p, s32 o) {
    B1 r;
    r.v = 0;
    if (*(u8 *)PS2_PTR(p + o) == 0) r.v = is1(*(u8 *)PS2_PTR(p + o + 1));
    return r.v;
}
#define VC(o, off) PS2_CALLFN(void, (s32), *(s32 *)PS2_PTR(*(s32 *)PS2_PTR((o) + 8) + (off) + 4))( \
    (o) + *(s16 *)PS2_PTR(*(s32 *)PS2_PTR((o) + 8) + (off)))

void func_00110140(s32 a0) {
    s32 s;
    s32 g;
    s32 n = *(s32 *)PS2_PTR(a0 + 0xc);
    if (n > 0) {
        *(s32 *)PS2_PTR(a0 + 0xc) = n - 1;
        return;
    }
    if (av1_g_0042ca68[0] == 0) {
        g = av1_g_0042a8fc[0];
        s = PS2_CALLFN(s32, (s32, s32), *(s32 *)PS2_PTR(*(s32 *)PS2_PTR(g) + 0x2c))(g + *(s16 *)PS2_PTR(*(s32 *)PS2_PTR(g) + 0x28), 0);
        if (s == 0) return;
        if (av1_fn_0010f650(-1)) VC(a0, 0x60);
        if (av1_fn_0010f6c0(-1)) VC(a0, 0x68);
        if (av1_fn_0010f730(-1)) VC(a0, 0x70);
        if (av1_fn_0010f7a0(-1)) VC(a0, 0x78);
        if (chk(s, 0x10)) VC(a0, 0x80);
        if (chk(s, 0xc)) VC(a0, 0x98);
        if (chk(s, 0xa)) VC(a0, 0x90);
        if (chk(s, 0xe)) VC(a0, 0x88);
        if (chk(s, 0x1a)) VC(a0, 0xa0);
        if (chk(s, 0x1c)) VC(a0, 0xa8);
    } else {
        VC(a0, 0x98);
    }
}
