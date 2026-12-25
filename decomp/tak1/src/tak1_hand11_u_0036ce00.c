#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    s32 pad00[9];
    s32 server; /* 0x24: 0 while the other processor has none */
} Client;

#define PAD_SERVER 0x80000100U
#define PAD_VERSION 4

extern s32 av1_g_003e96e0[]; /* set once used */
extern s32 av1_g_003e96e4[]; /* whether to print messages */
extern u8 av1_g_00456b40[];  /* the two clients */
typedef struct {
    Client pads;
    Client extra;
} Clients;
#define CLIENTS ((Clients *)(void *)av1_g_00456b40)
extern const char av1_g_0041d5b0[];
extern const char av1_g_0041d5d8[];
extern s32 av1_fn_0038dec8(void *client, u32 id, s32 mode); /* looks for a server */
extern s32 av1_fn_0036dc08(void);                           /* version of the server */
extern s32 av1_fn_0036cf40(s32 mode);
extern void av1_fn_00381fe8(const char *fmt, ...); /* printf */

/* Connects to the controller servers of the other processor; returns 0 when they have the wrong version. */
s32 func_0036CE00(s32 mode) {
    s32 version;
    s32 i;

    av1_g_003e96e0[0] = 1;
    for (;;) {
        av1_fn_0038dec8(&CLIENTS->pads, PAD_SERVER, 0);
        if (CLIENTS->pads.server != 0) break;
        for (i = 0x10000; --i != -1;) { /* waits before the next try */
        }
    }
    for (;;) {
        av1_fn_0038dec8(&CLIENTS->extra, PAD_SERVER + 1, 0);
        if (CLIENTS->extra.server != 0) break;
        for (i = 0x10000; --i != -1;) { /* waits before the next try */
        }
    }
    version = av1_fn_0036dc08();
    if (version >> 8 != PAD_VERSION) {
        if (av1_g_003e96e4[0]) {
            av1_fn_00381fe8(av1_g_0041d5b0);
            av1_fn_00381fe8(av1_g_0041d5d8, PAD_VERSION, 0, version >> 8, version & 0xff);
        }
        return 0;
    }
    return av1_fn_0036cf40(mode);
}
