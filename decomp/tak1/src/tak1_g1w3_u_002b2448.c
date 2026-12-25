#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 g_00429a40[];
extern s32 func_0028d5c0(s32 a0, const char *a1, void *a2, s32 a3);

struct G {
    u8 pad0[0x28];
    s32 cur;
    s32 cur_arg;
    u8 pad1[0xc4];
    s32 list[20];
};

extern u8 g_00441408[];
#define G_00441408 (*(struct G *)(void *)g_00441408)

s32 func_002b2448(void *a0) {
    s32 r;
    s32 i;
    if (PS2_PTR(G_00441408.cur_arg) == a0) {
        return 1;
    }
    r = func_0028d5c0(0x82, (const char *)g_00429a40, a0, 0);
    if (r == 0) {
        r = func_0028d5c0(0x86, (const char *)g_00429a40, a0, 0);
    }
    if (r != 0) {
        for (i = 0; i < 20; i++) {
            if (G_00441408.list[i] == r) {
                break;
            }
        }
        if (G_00441408.list[i] != r) {
            for (i = 0; i < 20; i++) {
                if (G_00441408.list[i] == 0) {
                    G_00441408.list[i] = r;
                    break;
                }
            }
        }
    }
    G_00441408.cur_arg = PS2_ADDR(a0);
    G_00441408.cur = r;
    return r != 0;
}
