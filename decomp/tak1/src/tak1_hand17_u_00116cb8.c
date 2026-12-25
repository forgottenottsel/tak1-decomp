#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* An entry of a virtual table. */
typedef struct {
    s16 this_offset;
    s16 pad02;
    s32 function;
} Method;

/* Read as a whole. */
typedef union {
    Method method;
    u64 both;
} Entry;

/* A pointer to a member function: a virtual one has its number in the table, from 1, and the place of the table's address. */
typedef struct {
    s16 this_offset;
    s16 number; /* 0: none, below 0: not virtual */
    union {
        s32 function;
        s16 table_offset;
    } to;
} MemberFunction;

typedef struct {
    u8 pad00000[0x49c70];
    s32 next;            /* 0x49c70: address */
    u8 pad49c74[4];
    s32 thread;          /* 0x49c78: the thread it runs on */
    MemberFunction body; /* 0x49c7c */
} Screen;

extern s32 av1_gp_00420f04;  /* the first open screen */
extern s32 av1_g_0042cb10;   /* the thread that runs now */
extern u8 av1_g_00420f08[];  /* for a screen that has none */
extern void av1_fn_0021f948(void);

static __inline__ void run_body(Screen *screen) {
    s32 number = screen->body.number;
    s32 function;
    s32 delta;
    s32 offset;
    Entry entry;

    if (number >= 0) {
        s32 table = *(s32 *)(void *)((u8 *)screen + screen->body.to.table_offset);

        entry.both = ((const Entry *)PS2_PTR(table))[number - 1].both;
        function = entry.method.function;
    } else {
        function = screen->body.to.function;
    }
    delta = screen->body.this_offset;
    if (number >= 0) offset = entry.method.this_offset + delta;
    else offset = delta;
    PS2_CALLFN(void, (void *), function)((u8 *)screen + offset);
}

/* Runs the open screens that belong to this thread. */
void func_00116CB8(void) {
    Screen *screen;

    for (screen = (Screen *)PS2_PTR(av1_gp_00420f04); screen; screen = (Screen *)PS2_PTR(screen->next)) {
        if (screen->thread == av1_g_0042cb10) {
            if (screen->body.number == 0) screen->body = *(const MemberFunction *)(const void *)av1_g_00420f08;
            run_body(screen);
        }
    }
    av1_fn_0021f948();
}
