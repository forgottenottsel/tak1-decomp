#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
extern s32 av1_fn_002be098(void);
extern void av1_fn_002dc8b8(s32 self, f32 dt);

static __inline__ s32 le0_ad(s32 v) { return v < 1; }
typedef struct { u8 v; } B1_ad;
typedef union { u8 v; s32 i; } BU_ad;

static __inline__ u8 dead_ad(s32 p) {
    B1_ad r;
    r.v = 0;
    if (*(u8 *)PS2_PTR(p + 0xad) != 0) r.v = le0_ad(*(s32 *)PS2_PTR(p + 0xb0));
    return r.v;
}

void func_00301930(void) {
    s32 p = av1_fn_002be098();
    if (p == 0) return;
    if (!dead_ad(p)) av1_fn_002dc8b8(p, 0.0f);
}
