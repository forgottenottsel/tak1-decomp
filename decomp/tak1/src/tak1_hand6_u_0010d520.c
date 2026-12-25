#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_0010cd80(s32 self, s32 a1);
extern void av1_fn_00136e80(s32 game, s32 a1);
extern s32 av1_fn_00226b30(s32 slot, s32 id);
extern s32 av1_fn_00226b80(s32 slot, s32 a1);
extern void av1_fn_00227348(s32 slot, s32 a1);
extern void av1_fn_00228eb8(s32 cam, s32 pos);
extern void av1_fn_002acf70(s32 a0, s32 a1);
extern s32 av1_fn_002ad0b0(void);
extern s32 av1_fn_002ad0e8(void);
extern s32 av1_fn_002ae140(s32 i);
extern void av1_fn_0034e128(s32 bus);
extern s32 av1_g_00421f38;
extern s32 av1_g_0042820c;
extern s32 av1_g_0042b988;

#define W_10d520(p, o) (*(s32 *)PS2_PTR((p) + (o)))
#define F_10d520(p, o) (*(f32 *)PS2_PTR((p) + (o)))
#define B_10d520(p, o) (*(u8 *)PS2_PTR((p) + (o)))
#define Q_10d520(p, o) (*(ps2_u128 *)PS2_PTR((p) + (o)))

/* Level-slot table: 240 bytes per slot. */
#define SLOT_10d520(self) (W_10d520(self, 0x40) * 240 + av1_g_0042820c)

/* Copies nine floats (a 3x3 matrix) member by member. */
static inline void copy9_10d520(f32 *d, const f32 *s) {
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    d[3] = s[3];
    d[4] = s[4];
    d[5] = s[5];
    d[6] = s[6];
    d[7] = s[7];
    d[8] = s[8];
}

/* Stores a viewport parameter and marks the viewport dirty when it changes. */
#define view_set_10d520(off, v) \
    { \
        s32 vp = av1_fn_002ae140(0) + 16; \
        f32 nv = (v); \
        if (F_10d520(vp, off) != nv) { \
            F_10d520(vp, off) = nv; \
            B_10d520(vp, 0x90) = 1; \
            B_10d520(vp, 0x70) = 1; \
        } \
    }

/* Enters a level slot: pauses audio, restores the saved camera, applies the view. */
s32 func_0010D520(s32 self, s32 force) {
    s32 flags = W_10d520(self, 0x2c);
    s32 resume;
    s32 e;
    s32 g;
    s32 p;

    if (!((flags >> 11) & 1) || (!(flags & 0x20) && !force)) {
        return 0;
    }
    resume = 0;
    if (av1_fn_002ad0e8() != 0 || av1_fn_002ad0b0() != 0) {
        resume = 1;
    }
    av1_fn_0034e128(av1_g_0042b988 + 200);
    av1_fn_0010cd80(self, 0);
    if (resume) {
        av1_fn_002acf70(0, 1);
    }
    e = 240;
    av1_fn_00227348(av1_g_0042820c + W_10d520(self, 0x40) * e, 1);
    if (!(W_10d520(self, 0x2c) & 0x10)) {
        e = W_10d520(self, 0x40) * e;
        e += av1_g_0042820c;
        if (av1_fn_00226b30(e + 116, W_10d520(self, 0x44)) != 0) {
            W_10d520(e, 0x90) = 0;
            if (B_10d520(e, 0x88)) {
                s32 src = e + 0x40;
                s32 dst = e + 0xa0;
                F_10d520(e, 0x90) = F_10d520(e, 0x8c);
                Q_10d520(dst, 0) = Q_10d520(src, 0);
                copy9_10d520(PS2_PTR(dst + 16), PS2_PTR(src + 16));
            }
        }
        av1_fn_00228eb8(av1_fn_00226b80(SLOT_10d520(self) + 116, 4), self + 80);
        view_set_10d520(8, F_10d520(self, 0x60))
        view_set_10d520(12, F_10d520(self, 0x64))
    }
    av1_fn_00136e80(av1_g_00421f38, 1);
    g = av1_g_00421f38;
    p = W_10d520(g, 0x254) ? W_10d520(g, 0x24c) : 0;
    W_10d520(p, 0x2a0) = 0;
    return 1;
}
