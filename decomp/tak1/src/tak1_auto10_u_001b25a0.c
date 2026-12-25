#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void *av1_fn_00136bf0(void);
extern u64 av1_g_00422160;
extern u8 av1_g_003ded38[];
extern void av1_fn_00380ef8(char *dst, const char *src);
extern u8 av1_g_004257f0[];
extern void av1_fn_00224a50(void *a0, char *a1);

struct Ent1B25A0 {
    s32 name; /* const char * */
    u8 pad[24];
};

/* Builds "<8-byte prefix><table name>\\PlatCam" in a stack buffer and passes it on. */
void func_001B25A0(void *a0)
{
    u64 buf[32];
    u8 *s = (u8 *)PS2_PTR(*(s32 *)((u8 *)av1_fn_00136bf0() + 0x21c));

    const char *n;
    av1_fn_00136bf0();
    n = (const char *)PS2_PTR(((struct Ent1B25A0 *)av1_g_003ded38)[*(s32 *)(s + 4)].name);
    buf[0] = av1_g_00422160;
    av1_fn_00380ef8((char *)buf, n);
    av1_fn_00380ef8((char *)buf, (const char *)av1_g_004257f0);
    av1_fn_00224a50(a0, (char *)buf);
}
