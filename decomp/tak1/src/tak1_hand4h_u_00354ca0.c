#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_00353cf0(s32 a0);
extern s32 av1_fn_0021d158(s32 a0);
extern s32 av1_fn_0021d208(s32 a0);
extern void av1_fn_0021d2b8(s32 a0);
extern void av1_fn_00380c84(s32 a0, s32 a1, s32 a2);
extern void av1_fn_00380d34(s32 a0, s32 a1, s32 a2);
extern void av1_fn_00380e38(s32 a0, s32 a1, s32 a2);
extern u8 av1_g_00419d20[];

typedef struct {
s32 v;
} __attribute__((packed)) T_354ca0;

#define VD (*(s32 *)PS2_PTR(v + 0))
#define VN (*(s32 *)PS2_PTR(v + 4))
#define VC (*(s32 *)PS2_PTR(v + 8))
#define VG (*(s32 *)PS2_PTR(v + 12))
#define VZ (*(u8 *)PS2_PTR(v + 16))

static __inline__ s32 ins_354ca0(s32 v, s32 idx, T_354ca0 *item) {
s32 p;
s32 m;
if (VN == VC) {
s32 old = idx * 4;
s32 sz = (idx + VG) * 4;
s32 nd = av1_fn_0021d208(sz);
if (nd == 0) return 0;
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
*(T_354ca0 *)PS2_PTR(p) = *item;
VN = VN + 1;
return 1;
}

static __inline__ s32 push_354ca0(s32 v, T_354ca0 *item) {
return ins_354ca0(v, VN, item);
}

s32 func_00354CA0(s32 a0) {
s32 pool = a0 + 104;
s32 c;
s32 v;
s32 item;
av1_fn_00353cf0(a0);
*(s32 *)PS2_PTR(a0 + 100) = PS2_ADDR(av1_g_00419d20);
*(s32 *)PS2_PTR(pool + 4) = 8;
*(s32 *)PS2_PTR(a0 + 104) = 0;
*(u8 *)PS2_PTR(pool + 12) = 0;
if (*(s32 *)PS2_PTR(pool + 4) == 0) {
c = 1;
v = av1_fn_0021d158(20);
*(s32 *)PS2_PTR(v + 0) = av1_fn_0021d208(c * 4);
*(s32 *)PS2_PTR(v + 8) = c;
*(s32 *)PS2_PTR(v + 4) = 0;
*(s32 *)PS2_PTR(v + 12) = 0;
*(u8 *)PS2_PTR(v + 16) = 0;
*(u8 *)PS2_PTR(v + 17) = 0;
} else {
c = 4;
v = av1_fn_0021d158(20);
*(s32 *)PS2_PTR(v + 0) = av1_fn_0021d208(32);
*(s32 *)PS2_PTR(v + 8) = 8;
*(s32 *)PS2_PTR(v + 12) = c;
*(s32 *)PS2_PTR(v + 4) = 0;
*(u8 *)PS2_PTR(v + 16) = 0;
*(u8 *)PS2_PTR(v + 17) = 0;
}
*(s32 *)PS2_PTR(pool + 8) = v;
item = av1_fn_0021d208(1792);
if (item != 0) {
u8 ok = push_354ca0(*(s32 *)PS2_PTR(pool + 8), (T_354ca0 *)&item);
if (ok) {
s32 n = item;
s32 first;
s32 last;
u32 i;
for (i = 0; i < 8; i++) {
s32 nx;
if (i == 0) first = n;
nx = n + 224;
if (i == 7) last = n;
*(s32 *)PS2_PTR(n) = nx;
n = nx;
}
*(s32 *)PS2_PTR(last) = *(s32 *)PS2_PTR(pool);
*(s32 *)PS2_PTR(pool) = first;
}
}
return a0;
}
