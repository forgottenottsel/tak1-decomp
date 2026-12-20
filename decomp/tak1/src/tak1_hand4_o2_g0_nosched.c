#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0010c970(s32, s32);
extern s32 av1_fn_00385298(const char *, const char *);
extern void av1_fn_0038131c(char *);

s32 func_0010CAE0(s32 a0) {
char buf[0x70];
av1_fn_0038131c(buf);
do {
if (av1_fn_0010c970(a0, 1) == 0) return 0;
} while (*(s32 *)PS2_PTR(a0 + 332) != 4 || av1_fn_00385298(buf, (const char *)PS2_PTR(a0 + 348)) != 0);
return 1;
}
