#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0021d208(s32 a0);
extern void av1_fn_0021d2b8(s32 a0);
extern void av1_fn_00380c84(s32 a0, s32 a1, s32 a2);
extern void av1_fn_00380d34(s32 a0, s32 a1, s32 a2);
extern void av1_fn_00380e38(s32 a0, s32 a1, s32 a2);

typedef struct {
s32 v;
} __attribute__((packed)) T_365580;

#define VD (*(s32 *)PS2_PTR(v + 0))
#define VN (*(s32 *)PS2_PTR(v + 4))
#define VC (*(s32 *)PS2_PTR(v + 8))
#define VG (*(s32 *)PS2_PTR(v + 12))
#define VZ (*(u8 *)PS2_PTR(v + 16))

static __inline__ void ins_365580(s32 v, s32 idx, T_365580 *item) {
s32 p;
s32 m;
if (VN == VC) {
s32 old = idx * 4;
s32 sz = (idx + VG) * 4;
s32 nd = av1_fn_0021d208(sz);
if (nd == 0) return;
if (VD != 0) {
av1_fn_00380c84(nd, VD, old);
if (VD != 0) av1_fn_0021d2b8(VD);
}
VD = nd;
VC = VC + VG;
if (VZ != 0) av1_fn_00380e38(nd + old, 0, sz - old);
}
p = VD + idx * 4;
m = VN - idx;
if (m != 0) av1_fn_00380d34(p + 4, p, m * 4);
*(T_365580 *)PS2_PTR(p) = *item;
VN = VN + 1;
}

s32 func_00365580(s32 a0, s32 a1) {
T_365580 item;
s32 v;
if (*(u8 *)PS2_PTR(a0 + 44) != 0) return 0;
if (a1 == 0) return 0;
v = *(s32 *)PS2_PTR(a0 + 32);
item.v = a1;
ins_365580(v, VN, &item);
return 1;
}
