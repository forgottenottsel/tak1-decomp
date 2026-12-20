#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002be098(s32 a0, s32 a1);
extern void av1_fn_002bdf98(s32 a0, s32 a1, s32 a2);

typedef struct { s32 v; s32 b; s32 c; } E_16e1b8;
typedef struct { u8 pad[24]; E_16e1b8 e[1]; } T_16e1b8;

static __inline__ s32 has_16e1b8(s32 t, s32 i) {
s32 r = 0;
if (*(s32 *)PS2_PTR(t + 792) == i || *(s32 *)PS2_PTR(t + 800) == i || *(s32 *)PS2_PTR(t + i * 12 + 24) != 0) r = 1;
return r;
}

void func_0016E1B8(s32 a0, s32 a1) {
s32 g = av1_fn_002be098(a0, a1);
s32 i = av1_fn_002be098(a0, a1);
s32 r = 0;
u8 ok = has_16e1b8(*(s32 *)PS2_PTR(g + 15944), i);
if (ok) r = ((T_16e1b8 *)PS2_PTR(*(s32 *)PS2_PTR(g + 15944)))->e[i].v;
av1_fn_002bdf98(a0, a1, r);
}
