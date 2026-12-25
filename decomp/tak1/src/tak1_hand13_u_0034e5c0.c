#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* An entry of a class's table of functions: what to add to the object, and the function. */
typedef struct {
    s16 offset;
    s16 pad2;
    u32 call;
} Method;

#define NAME_SIZE 0x4c

/* A sound that waits for its turn. */
typedef struct Request {
    s32 id;                   /* 0x00 */
    char name[NAME_SIZE];     /* 0x04 */
    s32 started;              /* 0x50 */
    f32 volume;               /* 0x54 */
    u8 loops;                 /* 0x58 */
    f32 pitch;                /* 0x5c */
    s32 param[3];             /* 0x60 */
    s32 previous; /* 0x6c */
    s32 next;     /* 0x70 */
    s32 pad74;
} Request;

typedef struct {
    s32 first; /* 0x00 */
    s32 last;  /* 0x04 */
    s32 pad08;
    s32 count;      /* 0x0c */
} List;

typedef struct {
    u8 pad00[0x20];
    s32 methods; /* 0x20 */
} Output;

typedef struct {
    s32 output;  /* 0x00 */
    u8 has_folder;   /* 0x04 */
    char folder[0x7b]; /* 0x05 */
    s32 playing;     /* 0x80 */
    s32 pad84[2];
    s32 waited;      /* 0x8c */
    s32 pad90[4];
    List list;       /* 0xa0 */
} Queue;

#define PREPARE 11

extern void *av1_fn_0021d158(s32 size);   /* takes memory */
extern void av1_fn_0021d2b8(void *memory); /* gives it back */
extern char *av1_fn_0038131c(char *to, const char *from); /* strcpy */
extern s32 av1_fn_00381438(const char *text); /* strlen */
extern void av1_fn_0034e768(void *queue, const char *name, char *to);

/* Adds a sound to the queue; returns 0 when it cannot. */
s32 func_0034E5C0(Queue *queue, const char *name, f32 volume, f32 pitch, s32 loops, s32 param0, s32 param1, s32 param2, s32 id) {
    Request *request;
    List *list;
    s32 waiting;
    s32 has_folder;

    if (!name || !*name) return 0;
    request = av1_fn_0021d158(sizeof(Request));
    if (!request) return 0;
    has_folder = queue->has_folder;
    request->id = id;
    if (!has_folder) {
        av1_fn_0038131c(request->name, name);
    } else {
        av1_fn_0038131c(request->name, queue->folder);
        av1_fn_0034e768(queue, name, &request->name[av1_fn_00381438(request->name)]);
    }
    request->loops = (u8)loops;
    request->pitch = pitch;
    request->volume = volume;
    request->param[0] = param0;
    request->param[1] = param1;
    request->param[2] = param2;
    request->started = 0;
    if (!PS2_CALLFN(s32, (void *, char *), ((Method *)PS2_PTR(((Output *)PS2_PTR(queue->output))->methods))[PREPARE].call)((u8 *)PS2_PTR(queue->output) + ((Method *)PS2_PTR(((Output *)PS2_PTR(queue->output))->methods))[PREPARE].offset, request->name)) {
        av1_fn_0021d2b8(request);
        return 0;
    }
    list = &queue->list;
    waiting = list->count + (queue->playing != 0);
    if (waiting == 0) queue->waited = 0;
    if (!list->first) {
        list->last = PS2_ADDR(request);
        list->first = PS2_ADDR(request);
        request->next = 0;
        request->previous = 0;
    } else {
        request->next = 0;
        request->previous = list->last;
        ((Request *)PS2_PTR(list->last))->next = PS2_ADDR(request);
        list->last = PS2_ADDR(request);
    }
    list->count++;
    return 1;
}
