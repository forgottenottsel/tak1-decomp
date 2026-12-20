#include "ps2_vu0_mmi.h"

#include "ps2_types.h"
extern s32 av1_fn_003811d0(s32, const char *);
extern u8 av1_g_0040a930[];
struct E_1905f8 {
s32 name;
s32 x;
u32 val;
};
u32 func_001905F8(s32 a0, const char *s) {
struct E_1905f8 *e;
struct E_1905f8 *end;
(void)a0;
e = (struct E_1905f8 *)av1_g_0040a930;
end = e + 18;
do {
if (av1_fn_003811d0(e->name, s) == 0) break;
e++;
if (e >= end) return 0xffffffffU;
} while (1);
return e->val;
}
