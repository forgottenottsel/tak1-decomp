#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002be098(s32 a0, s32 a1);
extern char *av1_fn_002be150(s32 self, s32 ctx, u8 *flag);
extern void av1_fn_002c0900(s32 p, s32 *out, const char *s);
extern s32 av1_fn_0029c5e0(const char *s, s32 p, s32 id, f32 f);
extern void av1_fn_002bdf98(s32 a0, s32 a1, s32 a2);
extern void av1_fn_0021d348(void *a0);

void func_003098E0(s32 self, s32 ctx) {
    u8 f1;
    u8 f2;
    s32 id;
    s32 sub = av1_fn_002be098(self, ctx);
    char *s1 = av1_fn_002be150(self, ctx, &f1);
    char *s2 = av1_fn_002be150(self, ctx, &f2);
    s32 res;
    av1_fn_002c0900(*(s32 *)PS2_PTR(*(s32 *)PS2_PTR(sub + 0xa4) + 0x0c), &id, s1);
    res = av1_fn_0029c5e0(s2, sub, id, 0.0f);
    av1_fn_002bdf98(self, ctx, res);
    if (f2 != 0 && s2 != NULL) {
        av1_fn_0021d348(s2);
    }
    if (f1 != 0 && s1 != NULL) {
        av1_fn_0021d348(s1);
    }
}
