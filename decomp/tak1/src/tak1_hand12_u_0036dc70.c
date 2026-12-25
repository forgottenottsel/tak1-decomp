#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* Asks the other processor to read files from the disc. */
typedef struct {
    s32 file;     /* 0x00 */
    s32 pad04[2];
    s32 size;     /* 0x0c: of the part it can write by itself */
    s32 pad10;
    u32 loose;    /* 0x14: bytes before the first boundary of 16, sent along */
    s32 to;       /* 0x18: address after them */
    s32 pad1c;
    u8 bytes[16]; /* 0x20 */
} Request;

typedef struct {
    s32 pad00[9];
    s32 server; /* 0x24: 0 while the other processor has none */
} Client;

typedef struct {
    s32 count;
    s32 most;   /* 0x04 */
    s32 start;  /* 0x08 */
    s32 waiting;
    s32 attribute;
    s32 option; /* 0x14 */
} SemaInfo;

typedef struct {
    s32 result;
    s32 version; /* of the server */
    s32 library;
} Answer;

extern s32 av1_g_003e972c[]; /* semaphore: one request at a time */
extern s32 av1_g_003e9728[]; /* the function that runs */
extern u8 av1_g_00456e00[];  /* the client */
extern u8 av1_g_00456e80[];  /* the request */
extern u8 av1_g_004583c0[];  /* the answer */
#define CLIENT ((Client *)(void *)av1_g_00456e00)
#define REQUEST ((Request *)(void *)av1_g_00456e80)
#define ANSWER ((Answer *)(void *)av1_g_004583c0)
extern s32 av1_fn_0038b460(void *info); /* makes a semaphore */
extern s32 av1_fn_0038b480(s32 sema);   /* wakes who waits for it */
extern s32 av1_fn_0038b4a0(s32 sema);   /* waits for it */
extern s32 av1_fn_0038b4b0(s32 sema);   /* takes it if it is free */
extern s32 av1_fn_0038e098(void *client, s32 function, s32 mode, void *data, s32 size, void *reply, s32 reply_size, void *done, void *done_arg);
extern void av1_fn_0036e400(s32 a, void *b, void *c);
extern void av1_fn_0038d9b0(s32 mode);
extern s32 av1_fn_0038dec8(void *client, u32 id, s32 mode); /* looks for a server */
extern void av1_fn_00381fe8(const char *fmt, ...); /* printf */
extern const char av1_g_0041d6c0[];
extern const char av1_g_0041d6d8[];
extern const char av1_g_0041d700[];

#define DISC_SERVER 0x80000400U
#define CONNECT 254
#define OLDEST_SERVER 0x20a
#define OLDEST_LIBRARY 0x20e

/* Connects to the disc server; returns its answer, or a negative number for an error. */
s32 func_0036DC70(void) {
    SemaInfo info;
    s32 result;
    s32 i;

    if (av1_g_003e972c[0] < 0) {
        info.start = 1;
        info.most = 1;
        info.option = 0;
        av1_g_003e972c[0] = av1_fn_0038b460(&info);
    }
    av1_fn_0036e400(0, 0, 0);
    av1_fn_0038b4a0(av1_g_003e972c[0]);
    av1_fn_0038d9b0(0);
    for (;;) {
        if (av1_fn_0038dec8(CLIENT, DISC_SERVER, 0) < 0) {
            av1_fn_00381fe8(av1_g_0041d6c0);
            for (;;) {
            }
        }
        if (CLIENT->server != 0) break;
        for (i = 0x100000; --i != 0;) { /* waits before the next try */
        }
    }
    result = av1_fn_0038e098(CLIENT, CONNECT, 0, REQUEST, sizeof(Request), ANSWER, sizeof(Answer), 0, 0);
    av1_fn_0038b480(av1_g_003e972c[0]);
    if (result < 0) {
        CLIENT->server = 0;
        return result - 100;
    }
    if (ANSWER->version < OLDEST_SERVER) {
        av1_fn_00381fe8(av1_g_0041d6d8);
        CLIENT->server = 0;
        return -120;
    }
    if (ANSWER->library < OLDEST_LIBRARY) {
        av1_fn_00381fe8(av1_g_0041d700);
        CLIENT->server = 0;
        return -121;
    }
    return ANSWER->result;
}
