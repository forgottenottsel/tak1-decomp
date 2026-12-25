/* Console system library, reconstructed from the retail binary only. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
#if !defined(__mips__)
#include <stdarg.h>
#endif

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
    u32 mode;        /* 0x0c */
    s32 protection;  /* 0x10 */
    char name[1024]; /* 0x14 */
    s32 index;       /* 0x414 */
} Request;

extern u8 av1_g_0045c200[]; /* the request sent to the file server */
extern u8 av1_g_0045ce40[]; /* its first answer: whether it took the request */
extern u8 av1_g_0045d4c0[]; /* the client */
extern u8 av1_g_0045d2c0[]; /* the files */
extern s32 av1_g_003eb540; /* set once connected */
#define REQUEST ((Request *)(void *)av1_g_0045c200)
#define FILES ((File *)(void *)av1_g_0045d2c0)

extern s32 av1_g_003eb548; /* semaphore of the files */
extern s32 av1_fn_0038b480(s32 sema);      /* wakes who waits for it */
extern void *av1_fn_0038e788(void);        /* takes an unused file */
extern s32 av1_fn_0038ed90(void);          /* connects to the file server */
extern s32 av1_fn_0038ef58(void);
extern s32 av1_fn_0038ec90(s32 function); /* one request at a time: begins */
extern void av1_fn_0038ecc0(void);         /* and ends */
extern s32 av1_fn_0038b460(void *info);    /* makes a semaphore */
extern s32 av1_fn_0038b470(s32 sema);      /* deletes it */
extern s32 av1_fn_0038b4a0(s32 sema);      /* waits for it */
extern s32 av1_fn_0038e098(void *client, s32 function, s32 mode, void *data, s32 size, void *reply, s32 reply_size, void *done, void *done_arg);

#define UNCACHED(at) PS2_PTR(PS2_ADDR(at) | 0x20000000)

#define OPEN 0
#define IN_USE 0x10000000
#define NAME_SIZE 1024

enum { NO_ANSWER = -11, NO_FILE = -19, NOT_READY = -0x10004 };

/* Opens a file on the other processor; returns its number, or a negative number for an error.
 * The third argument, for new files, is optional. */
s32 func_0038F020(const char *name, u32 mode, ...) {
    Request *request = REQUEST;
    File *file;
    SemaInfo info;
    s32 result;
    s32 sema;
    s32 index;
    s32 number;
    s32 protection;
    s32 i;

    av1_fn_0038ec90(OPEN);
    if (av1_g_003eb540 == 0) av1_fn_0038ed90();
    if (av1_fn_0038ef58() != 0) {
        av1_fn_0038ecc0();
        return NOT_READY;
    }
    file = (File *)av1_fn_0038e788();
    if (file == 0) {
        av1_fn_0038ecc0();
        return NO_FILE;
    }
#if defined(__mips__)
    protection = *(s32 *)(void *)((u8 *)__builtin_next_arg(mode) - 48); /* the six registers saved as arguments */
#else
    {
        va_list args;
        va_start(args, mode);
        protection = va_arg(args, s32);
        va_end(args);
    }
#endif
    for (i = 0; i < NAME_SIZE; i++) {
        if ((request->name[i] = name[i]) == 0) break;
    }
    if (i == NAME_SIZE) request->name[NAME_SIZE - 1] = 0;
    index = (s32)(file - FILES);
    request->mode = mode & ~(u32)(IN_USE | 0x80000000U);
    request->protection = protection;
    request->index = index;
    info.most = 1;
    info.start = 0;
    info.option = 0;
    sema = av1_fn_0038b460(&info);
    request->sema = sema;
    request->result = PS2_ADDR(&result);
    request->result_size = 4;
    if (av1_fn_0038e098(av1_g_0045d4c0, OPEN, 0, REQUEST, sizeof(Request), av1_g_0045ce40, 4, 0, 0) < 0) {
        av1_fn_0038b470(sema);
        av1_fn_0038ecc0();
        return NO_ANSWER;
    }
    number = *(s32 *)UNCACHED(av1_g_0045ce40);
    av1_fn_0038ecc0();
    if (number == 0) {
        av1_fn_0038b470(sema);
        return NO_ANSWER;
    }
    av1_fn_0038b4a0(sema);
    av1_fn_0038b470(sema);
    if (result < 0) {
        av1_fn_0038b4a0(av1_g_003eb548);
        file->mode = 0;
        av1_fn_0038b480(av1_g_003eb548);
        return result;
    }
    number = index;
    av1_fn_0038b4a0(av1_g_003eb548);
    file->at_other = result;
    file->mode |= (s32)mode;
    av1_fn_0038b480(av1_g_003eb548);
    return number;
}
