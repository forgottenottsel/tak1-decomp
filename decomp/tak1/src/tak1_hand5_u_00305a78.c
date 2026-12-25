#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0021d348(s32);
extern s32 av1_fn_002be150(s32, s32, s32);
extern s32 av1_fn_002d2be0(void);
extern s32 av1_fn_002d2fc8(s32, s32, s32);

/* Load resource `id` and hand it to the object at +200; free the data again when it was allocated here. */
void func_00305A78(s32 self, s32 id) {
    ps2_u128 owned;
    s32 data = av1_fn_002be150(self, id, PS2_ADDR(&owned));
    s32 res = av1_fn_002d2fc8(av1_fn_002d2be0(), data, -1);
    s32 obj = *(s32 *)PS2_PTR(self + 200);
    s32 vt = *(s32 *)PS2_PTR(obj + 1308);
    s32 sub = obj + 1184;

    PS2_CALLFN(s32, (s32, s32), *(s32 *)PS2_PTR(vt + 92))(sub + *(s16 *)PS2_PTR(vt + 88), res);
    *(s32 *)PS2_PTR(obj + 1184) = obj;
    if (*(u8 *)&owned != 0 && data != 0) av1_fn_0021d348(data);
}
