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
extern void av1_fn_0038b6e0(s32 mode); /* writes the data cache back */

#define READ 6

/* Starts to read from a file on the disc; returns a negative number for an error. */
s32 func_0036E210(s32 file, u8 *to, s32 size) {
    s32 result;
    s32 loose;
    u8 *before;
    u32 i;

    if (av1_fn_0038b4b0(av1_g_003e972c[0]) < 0) return -200;
    if (CLIENT->server == 0) {
        av1_fn_0038b480(av1_g_003e972c[0]);
        return -100;
    }
    REQUEST->file = file;
    if (size <= 16) {
        REQUEST->loose = (u32)size;
        REQUEST->size = 0;
        REQUEST->to = 0;
    } else {
        before = to - 16;
        loose = (s32)(((u32)PS2_ADDR(to - 1) & 0xfffffff0U) - (u32)PS2_ADDR(before));
        REQUEST->loose = (u32)loose;
        REQUEST->size = size - loose;
        REQUEST->to = PS2_ADDR(to + loose);
    }
    for (i = 0; i < REQUEST->loose; i++) REQUEST->bytes[i] = to[i];
    av1_fn_0038b6e0(0);
    result = av1_fn_0038e098(CLIENT, READ, 1, REQUEST, sizeof(Request), ANSWER, 4, 0, 0);
    if (result == 0) av1_g_003e9728[0] = READ;
    else av1_fn_0038b480(av1_g_003e972c[0]);
    return result;
}
