#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_00385298(const char *s1, const char *s2);
extern u8 av1_g_003f9db0[];
extern u8 av1_g_004221b0[];

struct Ent1C3DC0 {
    s32 name; /* const char * */
    u8 pad[0x18];
    s32 val;
    u8 pad2[0x30];
};

/* Look a name up in the "none"-terminated table at 0x3f9db0; -1 if absent. */
u32 func_001C3DC0(void *a0, const char *key)
{
    s32 i;

    (void)a0;
    if (key != 0 && key[0] != 0) {
    i = 0;
    while (av1_fn_00385298((const char *)PS2_PTR(((struct Ent1C3DC0 *)av1_g_003f9db0)[i].name), (const char *)av1_g_004221b0) != 0) {
        if (av1_fn_00385298((const char *)PS2_PTR(((struct Ent1C3DC0 *)av1_g_003f9db0)[i].name), key) == 0) {
            return *(s32 *)(av1_g_003f9db0 + i * 0x50 + 0x1c);
        }
        i++;
    }
    }
    return 0xffffffffU;
}
