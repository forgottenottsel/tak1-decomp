#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002c6828(s32, char *);
extern u8 av1_g_00421cb0[];
extern u8 av1_g_00427098[];
extern u8 av1_g_00440d10[];
extern void av1_fn_00380ef8(char *, const char *);

s32 func_001FEBB8(s32 *a0, const char *a1) {
char buf[0x70];
s32 i;
*(u64 *)buf = *(u64 *)av1_g_00427098;
av1_fn_00380ef8(buf, a1);
i = 0;
while (buf[i] != 0) {
if (buf[i] == '.') {
buf[i] = 0;
break;
}
i++;
}
av1_fn_00380ef8(buf, (const char *)av1_g_00421cb0);
av1_fn_002c6828(*a0, buf);
return 1;
}
s32 func_002A2980(s32 a0) {
s32 i;
u8 *b = av1_g_00440d10;
for (i = 0; i < 3; i++) {
if (a0 == ((s32 *)(b + 0x114))[i]) break;
}
return i;
}
