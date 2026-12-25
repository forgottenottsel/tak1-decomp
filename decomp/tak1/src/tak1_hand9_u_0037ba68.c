#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_0039abb0(void *to, const void *from); /* copies the first word of a handle */
extern s32 av1_fn_0037c188(void *self, s32 type, u32 flags, const void *handle, s32 a4, s32 data, s32 extra, s32 count,
                            s32 a8, s32 a9);
extern void av1_fn_0037b6f0(void *self, const void *desc);
extern s32 av1_g_70002080[]; /* frame counter, in the scratchpad */
extern u8 av1_g_0041e178[]; /* vtable of the class built here */

#define HAS_EXTRA 0x800000U

/* Two words is an inference: the header leaves room for them, but only the first is ever copied. */
typedef struct {
    s32 id;
    s32 unknown;
} Handle;

typedef struct {
    u8 pad00[2];
    u16 type;     /* 0x02 */
    s32 count;    /* 0x04 */
    u32 flags;    /* 0x08 */
    s32 extra;    /* 0x0c: offset from this header, when HAS_EXTRA is set */
    u8 pad10[4];
    s32 base;     /* 0x14 */
    Handle handle; /* 0x18 */
    s32 offset;   /* 0x20 */
    s32 kind;     /* 0x24 */
    s32 size;     /* 0x28 */
} Header;

typedef struct {
    u8 pad00[0x14];
    s32 current;  /* 0x14 */
    u8 pad18[0xc];
    s32 vtable;   /* 0x24 */
    s32 frame;    /* 0x28 */
    s32 first;    /* 0x2c */
    s32 start;    /* 0x30 */
    u8 pad34[4];
    s32 data;     /* 0x38 */
    u8 pad3c[4];
    s32 used;     /* 0x40 */
    s32 size;     /* 0x44 */
} Stream;

/* Address of the optional data behind the header, or 0. */
static __inline__ s32 extra_data(const Header *desc) {
    return (desc->flags & HAS_EXTRA) ? PS2_ADDR(desc) + desc->extra : 0;
}

/* Constructor: builds the object from a resource header and marks it as last used on the previous frame. */
s32 func_0037BA68(Stream *self, const Header *desc, s32 a2, s32 a3) {
    Handle handle;
    s32 extra;
    s32 frame;

    av1_fn_0039abb0(&handle, &desc->handle);
    extra = extra_data(desc);
    av1_fn_0037c188(self, desc->type, desc->flags | 6 | (desc->kind == 9), &handle, 0, desc->base + desc->offset,
                    extra, desc->count, a2, a3);
    self->vtable = PS2_ADDR(av1_g_0041e178);
    self->used = 0;
    self->size = desc->size;
    av1_fn_0037b6f0(self, desc);
    frame = av1_g_70002080[0];
    self->first = self->start;
    self->current = self->data;
    self->frame = frame - 1;
    return PS2_ADDR(self);
}
