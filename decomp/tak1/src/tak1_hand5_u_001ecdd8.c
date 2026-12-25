#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_001be1d8(s32 a0, u8 *a1, s32 a2, s32 a3);
extern void av1_fn_002c3920(u8 *a0, s32 a1, s32 a2, s32 a3, s32 t0);
extern s32 av1_fn_003821d0(char *buf, const char *fmt, ...);
extern u8 av1_g_00423ea8[];
extern u8 av1_g_00426c40[];
extern u8 av1_g_004442a8[];
extern s32 av1_g_0042c6f0;
extern s32 av1_g_0042c790;
extern s32 av1_g_0042c794;
extern s32 av1_g_0042c820;
extern s32 av1_g_0042c824;
extern s32 av1_g_0042c850;
extern s32 av1_g_0042c854;

#define W_1ecdd8(p, o) (*(s32 *)PS2_PTR((p) + (o)))
#define ISA_1ecdd8(o, mask, tag) ((W_1ecdd8(o, 0) & (mask)) == (tag))

void func_001ECDD8(s32 self, s32 b) {
    struct {
        s32 flags0;
        u8 pad0[12];
        s32 flags1;
        u8 pad1[12];
        char buf[0x100];
        s32 arg;
    } L;

    L.flags0 = L.flags1 = W_1ecdd8(b, 0x10) & av1_g_0042c6f0;
    if (L.flags0 == 0) {
        av1_fn_001be1d8(W_1ecdd8(self, 0), av1_g_00423ea8, 1, 0);
    }
    if (!ISA_1ecdd8(b, av1_g_0042c794, av1_g_0042c790)) {
        return;
    }
    if (ISA_1ecdd8(b, av1_g_0042c824, av1_g_0042c820)) {
        av1_fn_002c3920(av1_g_004442a8, 0x20015, W_1ecdd8(self, 0), self, b != 0 ? b + 0x200 : 0);
        if (ISA_1ecdd8(b, av1_g_0042c854, av1_g_0042c850)) {
            s32 c;
            s32 vt;
            L.arg = b;
            c = W_1ecdd8(W_1ecdd8(self, 0), 0x40c);
            vt = W_1ecdd8(c, 4);
            PS2_CALLFN(void, (s32, s32 *), W_1ecdd8(vt, 0xc))(c + *(s16 *)PS2_PTR(vt + 8), &L.arg);
        }
    }
    av1_fn_003821d0(L.buf, (const char *)av1_g_00426c40, W_1ecdd8(W_1ecdd8(b, 0xa4), 0x94) + 0x20);
}
