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
    s32 result; /* s32 * */
    s32 result_size;
    s32 file; /* 0x0c */
    s32 index;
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

#define CLOSE 1

enum { NOT_CONNECTED = -1, BAD_FILE = -9, NO_ANSWER = -11 };

/* Closes a file; returns 0, or a negative number for an error. */
s32 func_0038F2A8(s32 number) {
    Request *request = REQUEST;
    File *file;
    SemaInfo info;
    s32 result;
    s32 sema;
    s32 taken;

    file = (File *)av1_fn_0038e810(number);
    av1_fn_0038ec90(CLOSE);
    if (av1_g_003eb540[0] == 0) {
        av1_fn_0038ecc0();
        return NOT_CONNECTED;
    }
    if (file == 0 || file->mode == 0) {
        av1_fn_0038ecc0();
        return BAD_FILE;
    }
    request->file = file->at_other;
    request->index = (s32)(file - FILES);
    info.most = 1;
    info.start = 0;
    info.option = 0;
    sema = av1_fn_0038b460(&info);
    request->sema = sema;
    request->result = PS2_ADDR(&result);
    request->result_size = 4;
    if (av1_fn_0038e098(av1_g_0045d4c0, CLOSE, 0, request, sizeof(Request), av1_g_0045ce40, 4, 0, 0) < 0) {
        av1_fn_0038b470(sema);
        av1_fn_0038ecc0();
        return NO_ANSWER;
    }
    file->mode = 0;
    taken = *(s32 *)UNCACHED(av1_g_0045ce40);
    av1_fn_0038ecc0();
    if (taken == 0) {
        av1_fn_0038b470(sema);
        return NO_ANSWER;
    }
    av1_fn_0038b4a0(sema);
    av1_fn_0038b470(sema);
    if (result < 0) return result;
    return 0;
}
