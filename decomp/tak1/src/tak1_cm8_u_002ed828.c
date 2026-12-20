#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
typedef struct { u8 v; } B1;
extern s32 av1_gp_0042ac68;
extern s32 av1_gp_0042ac64;
extern void av1_fn_00285628(ps2_u128 a0, s32 a1, f32 f0);
extern void av1_fn_00285d90(ps2_u128 a0, ps2_u128 a1, s32 a2, f32 f0);
extern void av1_fn_002855b0(ps2_u128 a0, ps2_u128 a1, s32 a2);
extern void av1_fn_002855e8(ps2_u128 a0, s32 a1, f32 f0);
static __inline__ s32 nz(s32 v) { return v != 0; }
static __inline__ u8 ok(s32 base, s32 i) {
    B1 r;
    s32 v = *(s32 *)PS2_PTR(base + i * 0x90 + 4);
    r.v = 0;
    if ((v & av1_gp_0042ac68) == 0) r.v = nz(v & av1_gp_0042ac64);
    return r.v;
}
#define ARR(a0) (*(s32 *)PS2_PTR((a0) + 0x54))
#define Q(a0, i) (*(ps2_u128 *)PS2_PTR(*(s32 *)PS2_PTR((a0) + 0xc) + (i) * 0x40 + 0x30))
#define F84(a0, i) (*(f32 *)PS2_PTR(ARR(a0) + (i) * 0x90 + 0x84))
#define F180(a0) (*(f32 *)PS2_PTR((a0) + 0x180))

void func_002ED828(s32 a0, s32 cnt, s32 a2) {
    s32 i;
    if (!ok(ARR(a0), 0) && ok(ARR(a0), 1)) {
        av1_fn_00285628(Q(a0, 0), cnt++ % 7, F180(a0) * F84(a0, 0));
    }
    for (i = 1; i < *(s32 *)PS2_PTR(a0 + 8); i++) {
        s32 inc = 0;
        s32 m = cnt % 7;
        if (ok(ARR(a0), i - 1)) {
            if (!ok(ARR(a0), i)) {
                if (i == *(s32 *)PS2_PTR(a0 + 8) - 1 || ok(ARR(a0), i + 1)) {
                    av1_fn_00285628(Q(a0, i), cnt % 7, F180(a0) * F84(a0, i));
                    inc = 1;
                }
            }
        } else if (!ok(ARR(a0), i)) {
            av1_fn_00285d90(Q(a0, i - 1), Q(a0, i), m, F180(a0) * F84(a0, i));
            av1_fn_00285d90(Q(a0, i - 1), Q(a0, i), m + 8, F180(a0) * (F84(a0, i) * 1.414f));
            inc = 1;
        }
        if (a2 != 0) {
            av1_fn_002855b0(Q(a0, i - 1), Q(a0, i), m);
            av1_fn_002855e8(Q(a0, i - 1), m, 0.05f);
            av1_fn_002855e8(Q(a0, i), m, 0.05f);
            inc = 1;
        }
        cnt += inc;
    }
}
