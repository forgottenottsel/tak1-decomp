#include "ps2_types.h"

extern s32 av1_s9w5s4_fn_00212798(f32 f12);
extern s32 av1_s9w5s4_fn_00381438(const char *s);
extern s32 av1_s9w5s4_fn_003821d0(s8 *a0, u8 *a1, s32 a2);
extern u8 av1_s9w5s4_g_003fdc70[];
extern u8 av1_s9w5s4_g_003fdc88[];
extern u8 av1_s9w5s4_g_003fdca0[];
extern u8 av1_s9w5s4_g_003fdcb8[];
extern u8 av1_s9w5s4_g_00427038[];
extern u8 av1_s9w5s4_g_00427048[];
extern u8 av1_s9w5s4_g_00427058[];
extern u8 av1_s9w5s4_g_00427068[];
extern u8 av1_s9w5s4_g_00427078[];
extern u8 av1_s9w5s4_g_00427088[];
extern void av1_s9w5s4_fn_002c6b30(u8 *obj, const char *s, s32 len);

struct Av1S9W5S4Entry {
    f32 f[8];
    s32 i0;
    s32 i1;
};

void av1_s9w5s4_001fe738(void *arg0, s32 arg1) {
    s8 sp[0x50];

    av1_s9w5s4_fn_003821d0(sp, av1_s9w5s4_g_00427038, av1_s9w5s4_fn_00212798((*(struct Av1S9W5S4Entry **)((u8 *)arg0 + 0x2C))[arg1].f[0]));
    av1_s9w5s4_fn_002c6b30(*(u8 **)((u8 *)arg0 + 0), (const char *)sp, av1_s9w5s4_fn_00381438((const char *)sp));
    av1_s9w5s4_fn_003821d0(sp, av1_s9w5s4_g_00427048, av1_s9w5s4_fn_00212798((*(struct Av1S9W5S4Entry **)((u8 *)arg0 + 0x2C))[arg1].f[1]));
    av1_s9w5s4_fn_002c6b30(*(u8 **)((u8 *)arg0 + 0), (const char *)sp, av1_s9w5s4_fn_00381438((const char *)sp));
    av1_s9w5s4_fn_003821d0(sp, av1_s9w5s4_g_00427058, av1_s9w5s4_fn_00212798((*(struct Av1S9W5S4Entry **)((u8 *)arg0 + 0x2C))[arg1].f[2]));
    av1_s9w5s4_fn_002c6b30(*(u8 **)((u8 *)arg0 + 0), (const char *)sp, av1_s9w5s4_fn_00381438((const char *)sp));
    av1_s9w5s4_fn_003821d0(sp, av1_s9w5s4_g_003fdc70, av1_s9w5s4_fn_00212798((*(struct Av1S9W5S4Entry **)((u8 *)arg0 + 0x2C))[arg1].f[3]));
    av1_s9w5s4_fn_002c6b30(*(u8 **)((u8 *)arg0 + 0), (const char *)sp, av1_s9w5s4_fn_00381438((const char *)sp));
    av1_s9w5s4_fn_003821d0(sp, av1_s9w5s4_g_003fdc88, av1_s9w5s4_fn_00212798((*(struct Av1S9W5S4Entry **)((u8 *)arg0 + 0x2C))[arg1].f[4]));
    av1_s9w5s4_fn_002c6b30(*(u8 **)((u8 *)arg0 + 0), (const char *)sp, av1_s9w5s4_fn_00381438((const char *)sp));
    av1_s9w5s4_fn_003821d0(sp, av1_s9w5s4_g_00427068, av1_s9w5s4_fn_00212798((*(struct Av1S9W5S4Entry **)((u8 *)arg0 + 0x2C))[arg1].f[5]));
    av1_s9w5s4_fn_002c6b30(*(u8 **)((u8 *)arg0 + 0), (const char *)sp, av1_s9w5s4_fn_00381438((const char *)sp));
    av1_s9w5s4_fn_003821d0(sp, av1_s9w5s4_g_003fdca0, av1_s9w5s4_fn_00212798((*(struct Av1S9W5S4Entry **)((u8 *)arg0 + 0x2C))[arg1].f[6]));
    av1_s9w5s4_fn_002c6b30(*(u8 **)((u8 *)arg0 + 0), (const char *)sp, av1_s9w5s4_fn_00381438((const char *)sp));
    av1_s9w5s4_fn_003821d0(sp, av1_s9w5s4_g_003fdcb8, av1_s9w5s4_fn_00212798((*(struct Av1S9W5S4Entry **)((u8 *)arg0 + 0x2C))[arg1].f[7]));
    av1_s9w5s4_fn_002c6b30(*(u8 **)((u8 *)arg0 + 0), (const char *)sp, av1_s9w5s4_fn_00381438((const char *)sp));
    av1_s9w5s4_fn_003821d0(sp, av1_s9w5s4_g_00427078, (*(struct Av1S9W5S4Entry **)((u8 *)arg0 + 0x2C))[arg1].i0);
    av1_s9w5s4_fn_002c6b30(*(u8 **)((u8 *)arg0 + 0), (const char *)sp, av1_s9w5s4_fn_00381438((const char *)sp));
    av1_s9w5s4_fn_003821d0(sp, av1_s9w5s4_g_00427088, (*(struct Av1S9W5S4Entry **)((u8 *)arg0 + 0x2C))[arg1].i1);
    av1_s9w5s4_fn_002c6b30(*(u8 **)((u8 *)arg0 + 0), (const char *)sp, av1_s9w5s4_fn_00381438((const char *)sp));
}
