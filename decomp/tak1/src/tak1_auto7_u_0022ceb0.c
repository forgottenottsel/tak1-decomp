#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_00381438(const char *s);
extern s32 av1_fn_0022ce28(s8 ch, const char *s);
extern u8 av1_g_00428560[];

/* Strip trailing characters that appear in the set at 0x428560. */
void func_0022CEB0(char *a0)
{
    s32 n = av1_fn_00381438(a0);
#if defined(__mips__)
    char *p = (char *)PS2_PTR(n + PS2_ADDR(a0));
#else
    char *p = a0 + n;
#endif
    while (n > 0 && av1_fn_0022ce28(*(s8 *)(p - 1), (const char *)av1_g_00428560)) {
        p--;
        n--;
        *p = 0;
    }
}
