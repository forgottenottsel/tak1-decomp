#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void *av1_fn_002be098(void);
extern s32 av1_g_004283ac;
extern u8 av1_g_00424188[];
extern void av1_fn_0022a780(s32 a0, const char *fmt, ...);
extern u8 av1_g_00424198[];

/* Debug dump: "List Count: %i" then " Item[%i] = %i" per entry. */
void func_0017ED40(void)
{
    s32 i = 0;
    s32 *l = (s32 *)av1_fn_002be098();

    av1_fn_0022a780(av1_g_004283ac, (const char *)av1_g_00424188, l[1]);
    for (; i < l[1]; i++) {
        s32 o = i * 4;
        av1_fn_0022a780(av1_g_004283ac, (const char *)av1_g_00424198, i, *(s32 *)((u8 *)PS2_PTR(l[0]) + o));
    }
}
