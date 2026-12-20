#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
extern s32 av1_fn_00139320(s32);
extern void av1_fn_00380ef8(char *, const char *);
extern u8 av1_g_00422160[];
extern u8 av1_g_00422168[];

struct S8_138730 {
char c[8];
};

char *func_001386D0(s32 a0, char *buf) {
*(struct S8_138730 *)buf = *(struct S8_138730 *)av1_g_00422160;
av1_fn_00380ef8(buf, (const char *)PS2_PTR(av1_fn_00139320(a0)));
av1_fn_00380ef8(buf, (const char *)av1_g_00422168);
return buf;
}
