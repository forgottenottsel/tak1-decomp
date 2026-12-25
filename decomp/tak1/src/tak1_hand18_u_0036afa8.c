#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u8 pad0000[0x24]; s32 server; } RpcClient;

extern s32 av1_g_003e7b90[];  /* debug level */
extern s32 av1_g_003e7b9c[];  /* last command */
extern volatile s32 av1_g_003e7ba8[];  /* semaphore */
extern s32 av1_g_003e7bb8[];  /* not bound while negative */
extern s32 av1_g_00456890[];
extern u8 av1_g_00456898[];
extern u8 av1_g_003e8d50[]; /* RpcClient */
extern const u8 av1_g_0041d1a8[];
extern const u8 av1_g_0041d1d0[];
extern void av1_fn_0036aae0(void);
extern s32 av1_fn_0038b4b0(s32 semaphore);
extern s32 av1_fn_0038b480(s32 semaphore);
extern void av1_fn_0038d258(const char *format, ...);
extern s32 av1_fn_0038b360(s32 thread, void *status);
extern s32 av1_fn_0036b1b0(s32 no_wait);
extern void av1_fn_0038d9b0(s32 mode);
extern s32 av1_fn_0038dec8(void *client, u32 number, s32 mode);

static __inline__ void wait_a_little(void) {
    s32 n = 0x100000;
    for (; n != -1; n--) {}
}

/* Starts a command: takes the semaphore and, the first time, connects to the server. Returns 0 if another command is running. */
s32 func_0036AFA8(s32 command) {
    av1_fn_0036aae0();
    if (av1_g_003e7ba8[0] != av1_fn_0038b4b0(av1_g_003e7ba8[0])) {
        if (av1_g_003e7b90[0] > 0) av1_fn_0038d258((const char *)av1_g_0041d1a8, command, av1_g_003e7b9c[0]);
        return 0;
    }
    av1_g_003e7b9c[0] = command;
    av1_fn_0038b360(av1_g_00456890[0], av1_g_00456898);
    if (av1_fn_0036b1b0(1)) {
        av1_fn_0038b480(av1_g_003e7ba8[0]);
        return 0;
    }
    av1_fn_0038d9b0(0);
    if (av1_g_003e7bb8[0] >= 0) return 1;
    for (;;) {
        if (av1_fn_0038dec8(av1_g_003e8d50, 0x80000595U, 0) < 0) {
            if (av1_g_003e7b90[0] > 0) av1_fn_0038d258((const char *)av1_g_0041d1d0);
            wait_a_little();
        } else {
            if (((RpcClient *)(void *)av1_g_003e8d50)->server) break;
            wait_a_little();
        }
    }
    av1_g_003e7bb8[0] = 0;
    return 1;
}
