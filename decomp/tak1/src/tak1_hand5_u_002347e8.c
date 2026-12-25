#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
#if !defined(__mips__)
#include <stdarg.h>
#endif

extern s32 av1_fn_0021d158(s32 a0);
extern s32 av1_fn_0021d208(s32 a0);
extern void av1_fn_0021d348(s32 a0);
extern u8 av1_g_0040ee20[];

#define W(p, o) (*(s32 *)PS2_PTR((p) + (o)))

static __inline__ s32 aalloc_2347e8(s32 a, s32 size) {
s32 used = W(a, 12);
s32 p;
if ((u32)(used + size) >= (u32)W(a, 20)) return 0;
p = W(a, 0) + used;
W(p, 4) = W(a, 16);
W(a, 16) = W(a, 12);
W(a, 12) = W(a, 12) + size;
W(p, 8) = W(a, 12);
W(p, 12) = W(a, 12);
return p;
}

static __inline__ s32 anew_2347e8(s32 a) {
s32 o = aalloc_2347e8(a, 48);
if (o != 0) {
W(o, 0) = a;
W(o, 40) = 0;
W(o, 16) = PS2_ADDR(av1_g_0040ee20);
W(o, 36) = 0;
W(o, 44) = W(a, 0) + W(a, 12);
}
return o;
}

static __inline__ s32 hnew_2347e8(void) {
s32 o = av1_fn_0021d158(48);
W(o, 32) = 5;
W(o, 16) = PS2_ADDR(av1_g_0040ee20);
W(o, 0) = 0;
W(o, 40) = 0;
W(o, 36) = 0;
W(o, 44) = 0;
return o;
}

static __inline__ s32 hgrow_2347e8(s32 o, s32 need) {
s32 g = W(o, 32);
s32 step = g;
s32 nc;
s32 nd;
s32 i;
while (step < need) step += g;
nc = W(o, 40) + step;
nd = av1_fn_0021d208(nc * 4);
if (nd == 0) return 0;
for (i = 0; i < W(o, 40); i++) {
((s32 *)PS2_PTR(nd))[i] = ((s32 *)PS2_PTR(W(o, 44)))[i];
}
if (W(o, 44) != 0) av1_fn_0021d348(W(o, 44));
W(o, 44) = nd;
W(o, 40) = nc;
return 1;
}

static __inline__ s32 aget_2347e8(s32 a, s32 o, s32 need) {
s32 bytes = need * 4;
s32 r = bytes & 15;
s32 used;
s32 end;
if (r != 0) {
s32 t = bytes + 16;
bytes = t - r;
}
used = W(a, 12);
end = used + bytes;
if ((u32)end >= (u32)W(a, 20)) return 0;
W(a, 12) = end;
W(o, 8) = end;
W(o, 12) = W(a, 12);
return W(a, 0) + used;
}

static __inline__ s32 agrow_2347e8(s32 a, s32 o, s32 need) {
if (aget_2347e8(a, o, need) == 0) return 0;
W(o, 40) = W(o, 40) + need;
return 1;
}

static __inline__ s32 grow_2347e8(s32 o, s32 need) {
u8 ok;
s32 a = W(o, 0);
if (a == 0) ok = hgrow_2347e8(o, need);
else ok = agrow_2347e8(a, o, need);
return ok;
}

static __inline__ s32 slot_2347e8(s32 o) {
s32 c1 = W(o, 36) + 1;
s32 need = c1 - W(o, 40);
s32 n;
if (need > 0) {
u8 ok = grow_2347e8(o, need);
if (!ok) return 0;
}
n = W(o, 36);
W(o, 36) = n + 1;
return W(o, 44) + n * 4;
}

static __inline__ s32 destroy_2347e8(s32 o) {
if (o == 0) return 0;
if (W(o, 0) != 0) {
s32 a;
PS2_CALLFN(void, (s32, s32), W(W(o, 16), 12))(o + *(s16 *)PS2_PTR(W(o, 16) + 8), 2);
a = W(o, 0);
if (W(o, 12) == W(a, 12)) {
s32 prev = W(o, 4);
W(a, 16) = prev;
if ((u32)prev == 0xffffffffU) {
W(a, 12) = 0;
} else {
s32 q = W(a, 0) + prev;
s32 t = W(q, 12);
W(a, 12) = t;
W(q, 8) = t;
}
} else {
W(W(a, 0) + W(o, 8), 4) = W(o, 4);
if ((u32)W(o, 4) != 0xffffffffU) {
W(W(a, 0) + W(o, 4), 8) = W(o, 8);
}
}
} else {
PS2_CALLFN(void, (s32, s32), W(W(o, 16), 12))(o + *(s16 *)PS2_PTR(W(o, 16) + 8), 3);
}
return 0;
}

s32 func_002347E8(s32 a, ...) {
s32 o;
s32 item;
#if defined(__mips__)
s32 *ap;
#else
va_list ap;
#endif
if (a != 0) o = anew_2347e8(a);
else o = hnew_2347e8();
if (o == 0) return 0;
{
W(o, 36) = 0;
#if defined(__mips__)
{
u8 *next = (u8 *)__builtin_next_arg(a);
ap = (s32 *)((__builtin_args_info(0) < 8) ? (next - ((8 - __builtin_args_info(0)) * 8)) : next);
}
ap += 2;
item = ap[-2];
#else
va_start(ap, a);
item = va_arg(ap, s32);
#endif
while (item != 0) {
s32 s = slot_2347e8(o);
if (s == 0) break;
W(s, 0) = item;
#if defined(__mips__)
ap += 2;
item = ap[-2];
#else
item = va_arg(ap, s32);
#endif
}
#if !defined(__mips__)
va_end(ap);
#endif
}
if (W(o, 36) <= 0) return destroy_2347e8(o);
return o;
}
