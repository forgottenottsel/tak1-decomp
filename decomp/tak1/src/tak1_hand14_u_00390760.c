#include "ps2_vu0_mmi.h"

#include "ps2_types.h"

typedef struct { s32 number, handler; } SystemCall;


extern s32 av1_g_003ec0a8[];
extern u8 av1_g_003ebd38[];
extern void av1_fn_0038b6e0(s32 operation);
extern void av1_fn_003906f8(s32 to, const void *from, s32 size);
extern s32 av1_fn_00390740(s32 number);
extern void av1_fn_00390750(s32 number, s32 handler);

/* Copies the kernel patch into place, flushes the caches and installs the system calls. */
void func_00390760(void);
void func_00390760(void) {
    SystemCall *calls = (SystemCall *)(void *)av1_g_003ec0a8;
    u32 i;

    av1_fn_00390750(calls[0].number, calls[0].handler);
    av1_fn_003906f8((s32)0x80075000, av1_g_003ebd38, 0x328);
    av1_fn_0038b6e0(0);
    av1_fn_0038b6e0(2);
    av1_fn_00390750(calls[1].number, calls[1].handler);
    av1_fn_00390750(calls[2].number, calls[2].handler);
    for (i = 3; i < 8; i++) av1_fn_00390750(calls[i].number, av1_fn_00390740(calls[i].number));
}
