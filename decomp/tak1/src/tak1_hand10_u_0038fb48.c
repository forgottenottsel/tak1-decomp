/* Console system library, reconstructed from the retail binary only. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    s32 pad00[9];
    s32 server; /* 0x24: 0 while the other processor has none */
} Client;

typedef struct {
    s8 byte[4];
} Reply;

#define FILE_SERVER 0x80000006

extern s32 av1_g_003eb558[];  /* -1 until connected */
extern u8 av1_g_0045d940[];   /* the client */
extern u8 av1_g_0045d740[];   /* buffer for replies */
extern u8 av1_g_0045d968[];
extern s32 av1_fn_0038dec8(void *client, s32 id, s32 mode); /* looks for a server */
extern s32 av1_fn_0038e098(void *client, s32 function, s32 mode, void *data, s32 size, void *reply, s32 reply_size, void *done, void *done_arg);

/* Connects to the module loader of the other processor. */
s32 func_0038FB48(void) {
    s32 i;

    if (av1_g_003eb558[0] < 0) {
        for (;;) {
            if (av1_fn_0038dec8(av1_g_0045d940, FILE_SERVER, 0) < 0) return -1;
            if (((Client *)(void *)av1_g_0045d940)->server != 0) {
                av1_g_003eb558[0] = 0;
                if (av1_fn_0038e098(av1_g_0045d940, 255, 0, 0, 0, av1_g_0045d740, 4, 0, 0) < 0) return -0x10001;
                *(Reply *)(void *)av1_g_0045d968 = *(Reply *)(void *)av1_g_0045d740;
                return 0;
            }
            for (i = 0x100000; --i != -1;) { /* waits before the next try */
            }
        }
    }
    return 0;
}
