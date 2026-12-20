#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

s32 func_0036CC28(void) {
s32 s;
s32 r;
PS2_VU0_CFC2(s, 29);
if (s & 0x200) {
r = 1;
} else if (s & 0x400) {
r = 2;
} else if (s & 0x800) {
r = 3;
} else if (s & 0x100) {
r = 4;
} else {
r = 0;
}
return r;
}
