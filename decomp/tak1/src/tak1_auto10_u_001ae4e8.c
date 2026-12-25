#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void *av1_fn_00136bf0(void);
extern u64 av1_g_00422160[];
extern u8 av1_g_003ded38[];
extern void av1_fn_00380ef8(char *dst, const char *src);
extern u8 av1_g_004256d8[];
extern void av1_fn_001ae3a8(void *a0, char *a1);
extern s32 av1_g_0042ae8c;
extern u8 av1_g_004256e8[];
extern s32 av1_fn_002c6370(s32 a0, const char *a1, s32 a2);

struct Ent1AE4E8 {
    s32 name; /* const char * */
    u8 pad[24];
};

/* Builds "<8-byte prefix><table name>\\FollowCam", then caches the "CamNoCollide" id at +0xfc. */
void func_001AE4E8(u8 *a0)
{
    u64 buf[32];
    u8 *s = (u8 *)PS2_PTR(*(s32 *)((u8 *)av1_fn_00136bf0() + 0x21c));
    const char *n;

    av1_fn_00136bf0();
    n = (const char *)PS2_PTR(((struct Ent1AE4E8 *)av1_g_003ded38)[*(s32 *)(s + 4)].name);
    buf[0] = av1_g_00422160[0];
    av1_fn_00380ef8((char *)buf, n);
    av1_fn_00380ef8((char *)buf, (const char *)av1_g_004256d8);
    av1_fn_001ae3a8(a0, (char *)buf);
    *(s32 *)(a0 + 0xfc) = av1_fn_002c6370(av1_g_0042ae8c, (const char *)av1_g_004256e8, -1);
}
