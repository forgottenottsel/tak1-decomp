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
    s32 sector;
    s32 size;
    char name[16]; /* 0x08 */
    u8 date[8];    /* 0x18 */
    s32 flags;     /* 0x20 */
} File;

#define MOST_LETTERS 256
typedef struct {
    File file;                /* 0x000: filled in by the other processor */
    char path[MOST_LETTERS];  /* 0x024 */
    s32 to;                   /* 0x124: address of file */
} Search;

extern u8 av1_g_00456a80[]; /* the client */
extern u8 av1_g_00456900[]; /* the search */
extern u8 av1_g_00456a40[]; /* the answer */
#define CLIENT ((Client *)(void *)av1_g_00456a80)
#define SEARCH ((Search *)(void *)av1_g_00456900)
#define SEARCH_SERVER 0x80000597U

extern s32 av1_g_00456890[]; /* the thread that made the connection */
extern u8 av1_g_00456898[];  /* its state */
extern s32 av1_g_003e7b9c[]; /* the function that runs */
extern s32 av1_g_003e7bc0[]; /* 0 when connected */
extern const char av1_g_0041d138[];
extern const char av1_g_0041d158[];
extern const char av1_g_0041d170[];
extern const char av1_g_0041d180[];
extern const char av1_g_0041d190[];
extern s32 av1_fn_0036b1b0(s32 nowait);
extern s32 av1_fn_0038b360(s32 thread, void *state);
extern s32 av1_fn_0038b4b0(s32 sema); /* takes it if it is free */

/* Looks for a file on the disc; returns 0 when there is none. */
s32 func_0036ACA8(File *file, const char *path) {
    s32 result;
    s32 wait;
    s32 i;

    av1_fn_0036aae0();
    if (av1_g_003e7ba8[0] != av1_fn_0038b4b0(av1_g_003e7ba8[0])) return 0;
    av1_g_003e7b9c[0] = 1;
    av1_fn_0038b360(av1_g_00456890[0], av1_g_00456898);
    if (av1_fn_0036b1b0(1)) {
        av1_fn_0038b480(av1_g_003e7ba8[0]);
        return 0;
    }
    av1_fn_0038d9b0(0);
    if (av1_g_003e7bc0[0] < 0) {
        for (;;) {
            if (av1_fn_0038dec8(CLIENT, SEARCH_SERVER, 0) < 0) {
                if (av1_g_003e7b90[0] > 0) av1_fn_0038d258(av1_g_0041d138);
                for (wait = 0x100000; --wait != -1;) {
                }
                continue;
            }
            if (CLIENT->server != 0) {
                av1_g_003e7bc0[0] = 0;
                break;
            }
            for (wait = 0x100000; --wait != -1;) {
            }
        }
    }
    for (i = 0; i < MOST_LETTERS; i++) {
        if ((SEARCH->path[i] = path[i]) == 0) break;
    }
    if (i == MOST_LETTERS) SEARCH->path[MOST_LETTERS - 1] = 0;
    SEARCH->to = PS2_ADDR(SEARCH);
    if (av1_g_003e7b90[0] > 0) av1_fn_0038d258(av1_g_0041d158, SEARCH->path);
    av1_fn_0038d900(SEARCH, sizeof(Search));
    if (av1_fn_0038e098(CLIENT, 0, 0, SEARCH, sizeof(Search), av1_g_00456a40, 4, 0, 0) < 0) {
        av1_fn_0038b480(av1_g_003e7ba8[0]);
        return 0;
    }
    __builtin_memcpy(file, UNCACHED(SEARCH), sizeof(File));
    if (av1_g_003e7b90[0] > 0) av1_fn_0038d258(av1_g_0041d170, file->name);
    if (av1_g_003e7b90[0] > 0) av1_fn_0038d258(av1_g_0041d180, file->size);
    if (av1_g_003e7b90[0] > 0) av1_fn_0038d258(av1_g_0041d190, file->sector);
    result = *(s32 *)UNCACHED(av1_g_00456a40);
    av1_fn_0038b480(av1_g_003e7ba8[0]);
    return result;
}
