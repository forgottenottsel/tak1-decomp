#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0033c3e0(s32 a0);
extern s32 av1_fn_00287fe0(void *a0, s32 a1, f32 f12, f32 f13);
extern u8 av1_g_00421130[];

#define VC_11c030(o, off) PS2_CALLFN(void, (s32), *(s32 *)PS2_PTR(*(s32 *)PS2_PTR((o) + 416) + (off) + 4))((o) + *(s16 *)PS2_PTR(*(s32 *)PS2_PTR((o) + 416) + (off)))

static __inline__ f32 step_11c030(f32 f) {
return (f32)(s32)((f + 0.1f) * 10.0f + 0.5f) * 0.1f;
}

void func_0011C030(s32 a0) {
switch (av1_fn_0033c3e0(a0 + 0xb340)) {
case 0x102:
if (*(u8 *)PS2_PTR(a0 + 0x1b270) != 0) {
VC_11c030(a0, 0x518);
av1_fn_00287fe0(av1_g_00421130, 0, 1.0f, 2.0f);
}
break;
case 0x103:
*(f32 *)PS2_PTR(a0 + 0x1b27c) = step_11c030(*(f32 *)PS2_PTR(a0 + 0x1b27c));
if (1.0f < *(f32 *)PS2_PTR(a0 + 0x1b27c)) {
*(f32 *)PS2_PTR(a0 + 0x1b27c) = 1.0f;
} else {
VC_11c030(a0, 0x510);
av1_fn_00287fe0(av1_g_00421130, 0, 1.0f, 2.0f);
}
break;
case 0x104:
*(f32 *)PS2_PTR(a0 + 0x1b280) = step_11c030(*(f32 *)PS2_PTR(a0 + 0x1b280));
if (1.0f < *(f32 *)PS2_PTR(a0 + 0x1b280)) {
*(f32 *)PS2_PTR(a0 + 0x1b280) = 1.0f;
} else {
VC_11c030(a0, 0x510);
}
break;
case 0x105:
if (*(u8 *)PS2_PTR(a0 + 0x1b271) != 0) {
VC_11c030(a0, 0x520);
av1_fn_00287fe0(av1_g_00421130, 0, 1.0f, 2.0f);
}
break;
}
}
