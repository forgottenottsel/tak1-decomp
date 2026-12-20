#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
extern s32 av1_fn_0021ff30(void);

s32 func_001C7CA0(s32 a) {
s32 t = av1_fn_0021ff30();
if (t < a) {
a = a - t;
t = 0;
}
return t - a;
}
