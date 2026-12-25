/* Console system library, reconstructed from the retail binary only. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* A file opened on the other processor. */
typedef struct {
    s32 at_other; /* its number there */
    s32 mode;     /* 0 while unused */
    s32 pad08[2];
} File;

typedef struct {
    s32 count;
    s32 most;
    s32 start;
    s32 waiting;
    s32 attribute;
    s32 option;
} SemaInfo;

/* What every request starts with: how to hear of the result. */
typedef struct {
    s32 sema;
    s32 result; /* 0x04: address */
    s32 result_size;
    s32 file; /* 0x0c */
    s32 to; /* 0x10 */
    s32 n;
    s32 pad18;
    s32 index; /* 0x1c */
} Request;

extern u8 av1_g_0045c200[]; /* the request sent to the file server */
extern u8 av1_g_0045ce40[]; /* its first answer: whether it took the request */
extern u8 av1_g_0045d4c0[]; /* the client */
extern u8 av1_g_0045d2c0[]; /* the files */
extern s32 av1_g_003eb540[]; /* set once connected */
#define REQUEST ((Request *)(void *)av1_g_0045c200)
#define FILES ((File *)(void *)av1_g_0045d2c0)

extern void *av1_fn_0038e810(s32 file);    /* finds a file */
extern s32 av1_fn_0038ec90(s32 function); /* one request at a time: begins */
extern void av1_fn_0038ecc0(void);         /* and ends */
extern s32 av1_fn_0038b460(void *info);    /* makes a semaphore */
extern s32 av1_fn_0038b470(s32 sema);      /* deletes it */
extern s32 av1_fn_0038b4a0(s32 sema);      /* waits for it */
extern s32 av1_fn_0038e098(void *client, s32 function, s32 mode, void *data, s32 size, void *reply, s32 reply_size, void *done, void *done_arg);

#define UNCACHED(at) PS2_PTR(PS2_ADDR(at) | 0x20000000)

#define READ 2

extern u8 av1_g_0045ce80[]; /* where the server leaves the bytes that do not fill a cache line */
extern s32 av1_g_003eb54c[]; /* semaphore of the list below */
extern volatile s32 av1_g_003eb4c0[]; /* semaphores of requests nobody waits for, -1 for none; also changed by the interrupt */
extern s32 av1_fn_0038b480(s32 sema);
extern void av1_fn_0038d900(void *at, s32 size); /* writes the data cache back */

#define NO_WAIT 0x8000
#define IN_CACHE_FREE 0x20000000
#define MOST_UNWAITED 32

enum { NOT_CONNECTED = -1, BAD_FILE = -9, NO_ANSWER = -11 };

/* Reads n bytes of a file; returns how many it read, 0 when it does not wait, or a negative error. */
s32 func_0038F428(s32 number, void *to, s32 n) {
    Request *request = REQUEST;
    File *file;
    SemaInfo info;
    s32 result;
    s32 sema;
    s32 mode;
    s32 taken;
    s32 i;

    file = (File *)av1_fn_0038e810(number);
    av1_fn_0038ec90(READ);
    if (av1_g_003eb540[0] == 0) {
        av1_fn_0038ecc0();
        return NOT_CONNECTED;
    }
    if (file == 0 || file->mode == 0) {
        av1_fn_0038ecc0();
        return BAD_FILE;
    }
    mode = file->mode;
    request->file = file->at_other;
    request->index = (s32)(file - FILES);
    request->to = PS2_ADDR(to);
    request->n = n;
    info.most = 1;
    info.start = 0;
    info.option = 0;
    sema = av1_fn_0038b460(&info);
    request->sema = sema;
    request->result = PS2_ADDR(&result);
    request->result_size = 4;
    if (mode & NO_WAIT) {
        /* Lists the semaphore; a negative one tells the interrupt that nobody waits for it. */
        av1_fn_0038b4a0(av1_g_003eb54c[0]);
        for (i = 0; i < MOST_UNWAITED; i++) {
            if (av1_g_003eb4c0[i] == -1) {
                av1_g_003eb4c0[i] = request->sema;
                request->sema = -request->sema;
                break;
            }
        }
        av1_fn_0038b480(av1_g_003eb54c[0]);
    }
    if (!(mode & IN_CACHE_FREE)) av1_fn_0038d900(to, n);
    av1_fn_0038d900(av1_g_0045ce80, 0xa4);
    av1_fn_0038d900(request, sizeof(Request));
    if (av1_fn_0038e098(av1_g_0045d4c0, READ, 0, REQUEST, sizeof(Request), av1_g_0045ce40, 4, 0, 0) < 0) {
        av1_fn_0038b470(sema);
        av1_fn_0038ecc0();
        return NO_ANSWER;
    }
    taken = *(s32 *)UNCACHED(av1_g_0045ce40);
    av1_fn_0038ecc0();
    if (taken == 0) {
        av1_fn_0038b470(sema);
        return NO_ANSWER;
    }
    if (mode & NO_WAIT) {
        av1_fn_0038b470(sema);
        return 0;
    }
    av1_fn_0038b4a0(sema);
    av1_fn_0038b470(sema);
    return result;
}
