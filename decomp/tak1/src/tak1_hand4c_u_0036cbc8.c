#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u32 av1_fn_0036cc28(void);

s32 func_0036CBC8(void) {
s32 r = 0;
u32 v;
switch (av1_fn_0036cc28()) {
case 4:
PS2_VU0_CFC2(v, 28);
v |= 0x100;
PS2_VU0_CTC2(v, 28);
/* fall through */
case 0:
case 3:
r = 1;
break;
case 1:
case 2:
break;
}
return r;
}
