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
extern s32 av1_fn_0038e098(void *client, s32 function, s32 mode, void *data, s32 size, void *reply, s32 reply_size, void (*done)(void *), void *done_arg);

typedef struct {
    u8 tries;
    u8 speed;
    u8 format; /* what to read of each sector */
} Mode;

typedef struct {
    s32 sector;
    s32 count;
    s32 to;
    Mode mode;     /* 0x0c */
    s32 ends;      /* 0x10: address of the parts that cannot be written in place */
    s32 progress;  /* 0x14 */
} Request;

extern u8 av1_g_003e8d50[]; /* the client */
extern u8 av1_g_003e7c80[]; /* the request */
extern u8 av1_g_003e8c80[];
extern u8 av1_g_003e8d40[];
#define REQUEST ((Request *)(void *)av1_g_003e7c80)
#define PROGRESS ((s32 *)(void *)av1_g_003e8d40)
#define ENDS_SIZE 144
#define READ 1
#define NOT_READY 6

extern volatile s32 av1_g_003e7bb4[]; /* flags */
extern volatile s32 av1_g_003e7bd4[];
extern volatile s32 av1_g_003e7bb0[]; /* the function that runs */
extern const char av1_g_0041d2c0[];
extern const char av1_g_0041d2d8[];
extern s32 av1_fn_0036b118(void);         /* state of the drive */
extern s32 av1_fn_0036afa8(s32 function); /* waits for its turn */
extern void av1_fn_0036aa40(void *ends);  /* called when the data is there */

/* Starts to read sectors from the disc; returns 0 for an error. */
s32 func_0036B7D8(s32 sector, s32 count, u8 *to, Mode *mode) {
    Request *request = REQUEST;
    s32 size;

    if (!(av1_g_003e7bb4[0] & 1) && av1_fn_0036b118() == NOT_READY) return 0;
    if (av1_fn_0036afa8(4) == 0) return 0;
    request->sector = sector;
    request->count = count;
    request->to = PS2_ADDR(to);
    request->mode.tries = mode->tries;
    request->mode.speed = mode->speed;
    request->mode.format = mode->format;
    request->ends = PS2_ADDR(av1_g_003e8c80);
    request->progress = PS2_ADDR(av1_g_003e8d40);
    switch (mode->format) {
    case 1:
        size = count * 2328;
        break;
    case 2:
        size = count * 2340;
        break;
    case 0:
    default:
        size = count * 2048;
        break;
    }
    PROGRESS[0] = 0;
    if (!(av1_g_003e7bb4[0] & 2)) av1_fn_0038d900(to, size);
    av1_fn_0038d900(av1_g_003e8c80, ENDS_SIZE);
    av1_fn_0038d900(request, sizeof(Request));
    av1_fn_0038d900(PROGRESS, 4);
    if (av1_g_003e7b90[0] > 0) av1_fn_0038d258(av1_g_0041d2c0);
    av1_g_003e7bd4[0] = 1;
    av1_g_003e7bb0[0] = READ;
    if (av1_fn_0038e098(av1_g_003e8d50, READ, 1, request, sizeof(Request), 0, 0, av1_fn_0036aa40, av1_g_003e8c80) < 0) {
        av1_g_003e7bd4[0] = 0;
        av1_g_003e7bb0[0] = 0;
        av1_fn_0038b480(av1_g_003e7ba8[0]);
        return 0;
    }
    if (av1_g_003e7b90[0] > 0) av1_fn_0038d258(av1_g_0041d2d8);
    return 1;
}
