#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u8 pad[0x90]; s16 this_offset; s16 pad92; s32 function; } Methods;
typedef struct { u8 pad[4]; s32 methods; } Handler;

typedef struct {
    u8 pad000[0x294];
    s32 state;        /* 0x294 */
    u8 pad298[0x94];
    s32 form;         /* 0x32c */
    u8 pad330[0xf8];
    s32 next_handler; /* 0x428 */
    u8 pad42c[0x1524];
    u8 swim[0x230];   /* 0x1950 */
    u8 climb[4];      /* 0x1b80 */
} Actor;

typedef struct { s32 type; } Message;

/* Class ids: a message type belongs to a class when its masked bits equal the class value. */
extern s32 av1_g_0042c840[];
extern s32 av1_g_0042c844[];
extern s32 av1_g_0042c900[];
extern s32 av1_g_0042c904[];
extern s32 av1_fn_001f6e80(void *part, void *message, s32 arg);
extern s32 av1_fn_00208448(void *part, void *message, s32 arg);

static __inline__ s32 is_class(s32 type, s32 value, s32 mask) { type &= mask; return type == value; }

static __inline__ s32 is_disabled(const Actor *self) { return self->state >= 3; }

/* Offers a message to the actor's part for that class, else to the next handler. */
s32 func_001BD490(Actor *self, Message *message, s32 arg) {
    s32 next;
    const Methods *m;

    if (is_disabled(self)) return 0;
    if (is_class(message->type, av1_g_0042c840[0], av1_g_0042c844[0]) && (self->form == 9 || self->form == 6))
        return av1_fn_001f6e80(self->swim, message, arg);
    if (is_class(message->type, av1_g_0042c900[0], av1_g_0042c904[0]) && (self->form == 9 || self->form == 6))
        return av1_fn_00208448(self->climb, message, arg);
    next = self->next_handler;
    m = (const Methods *)PS2_PTR(((Handler *)PS2_PTR(next))->methods);
    return PS2_CALLFN(s32, (s32, void *, s32), m->function)(next + m->this_offset, message, arg);
}
