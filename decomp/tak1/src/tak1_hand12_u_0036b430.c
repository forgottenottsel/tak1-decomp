#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    s32 pad00[9];
    s32 server; /* 0x24: 0 while the other processor has none */
} Client;

#define UNCACHED(address) PS2_PTR((u32)PS2_ADDR(address) | 0x20000000U)
extern s32 av1_g_003e7b90[]; /* how much to print */
extern volatile s32 av1_g_003e7ba8[]; /* semaphore: one request at a time */
extern void av1_fn_0038d258(const char *fmt, ...); /* printf */
extern void av1_fn_0038d900(void *data, s32 size); /* writes it back from the data cache */
extern s32 av1_fn_0038b480(s32 sema);              /* wakes who waits for it */
extern s32 av1_fn_0038e098(void *client, s32 function, s32 mode, void *data, s32 size, void *reply, s32 reply_size, void *done, void *done_arg);
extern s32 av1_fn_0038dec8(void *client, u32 id, s32 mode); /* looks for a server */
extern void av1_fn_0038d9b0(s32 mode);
extern void av1_fn_0036aae0(void);

typedef struct {
    s32 ok;
    s32 library; /* versions, in hundredths (hexadecimal) */
    s32 driver;
    s32 kind;
} Answer;

extern u8 av1_g_00456aa8[]; /* the client */
extern u8 av1_g_00456b00[]; /* the mode, sent along */
extern u8 av1_g_003e8d80[]; /* the answer */
#define CLIENT ((Client *)(void *)av1_g_00456aa8)
#define SENT ((s32 *)(void *)av1_g_00456b00)
#define ANSWER ((Answer *)(void *)av1_g_003e8d80)
#define DISC_SERVER 0x80000592U
#define KIND_RETAIL 255
#define KIND_DEBUG 254
#define STOP 5

extern s32 av1_g_00456890[]; /* the thread that made the connection */
extern volatile s32 av1_g_003e7ba0[]; /* the callback's thread */
extern volatile s32 av1_g_003e7ba4[]; /* connecting */
extern volatile s32 av1_g_003e7bac[]; /* a semaphore */
extern volatile s32 av1_g_003e7bb4[]; /* flags */
extern s32 av1_g_003e7bb8[]; /* which servers are connected: 0, or -1 */
extern s32 av1_g_003e7bbc[];
extern s32 av1_g_003e7bc0[];
extern s32 av1_g_003e7bc4[];
extern s32 av1_g_003e7bc8[];
extern s32 av1_g_003e7bcc[];
extern s32 av1_g_003e7bd0[]; /* times connected */
extern const char av1_g_0041d248[];
extern const char av1_g_0041d268[];
extern s32 av1_fn_0036b250(s32 nowait);
extern s32 av1_fn_0038b350(void); /* id of this thread */
extern void av1_fn_0036ab78(void);
extern s32 av1_fn_0036ac40(void);

/* Sends the mode to the disc server, once there is one; returns a negative number for an error. */
static __inline__ s32 connect(s32 mode) {
    s32 found;
    s32 wait;

    for (;;) {
        found = av1_fn_0038dec8(CLIENT, DISC_SERVER, 0);
        if (found < 0) {
            if (av1_g_003e7b90[0] > 0) av1_fn_0038d258(av1_g_0041d248, found, av1_g_003e7bd0[0]);
            for (wait = 0x100000; --wait != -1;) {
            }
            continue;
        }
        if (CLIENT->server != 0) {
            SENT[0] = mode;
            av1_g_003e7bcc[0] = 0;
            av1_fn_0038d900(SENT, 4);
            return av1_fn_0038e098(CLIENT, 0, 0, SENT, 4, ANSWER, sizeof(Answer), 0, 0);
        }
        for (wait = 0x100000; --wait != -1;) {
        }
    }
}

/* Connects to the disc server; returns 0 for an error and 2 when its modules are too old. */
s32 func_0036B430(s32 mode) {
    s32 result;
    s32 library;
    s32 driver;
    s32 kind;

    if (av1_fn_0036b250(1)) return 0;
    av1_fn_0038d9b0(0);
    av1_g_00456890[0] = av1_fn_0038b350();
    av1_g_003e7ba4[0] = 1;
    av1_g_003e7bc0[0] = -1;
    av1_g_003e7bb8[0] = -1;
    av1_g_003e7bc8[0] = -1;
    av1_g_003e7bc4[0] = -1;
    av1_g_003e7bcc[0] = -1;
    av1_g_003e7bbc[0] = -1;
    av1_g_003e7bb4[0] = 0;
    av1_g_003e7bd0[0]++;
    if (connect(mode) < 0) {
        av1_g_003e7ba4[0] = 0;
        return 0;
    }
    library = *(s32 *)UNCACHED(&ANSWER->library);
    driver = *(s32 *)UNCACHED(&ANSWER->driver);
    kind = *(s32 *)UNCACHED(&ANSWER->kind);
    result = 1;
    if (kind != KIND_RETAIL) {
        if (kind == KIND_DEBUG) av1_g_003e7b90[0] = 1;
        else if (library / 256 < 2 || driver / 256 < 2) result = 2;
    }
    av1_g_003e7ba4[0] = 0;
    switch (mode) {
    case STOP:
        if (av1_g_003e7b90[0] > 0) av1_fn_0038d258(av1_g_0041d268);
        av1_fn_0036ab78();
        av1_g_003e7ba8[0] = -1;
        av1_g_003e7bac[0] = -1;
        av1_g_003e7ba0[0] = -1;
        break;
    case 0:
    case 1:
    default:
        av1_fn_0036aae0();
        av1_fn_0036ac40();
        break;
    }
    return result;
}
