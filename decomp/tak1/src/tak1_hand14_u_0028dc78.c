#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* The start of the header; the file does not align it. */
typedef struct { u8 version[2]; u16 flags; } __attribute__((packed)) Header;

/* The compressed stream being read. */
typedef struct {
    u32 flags;          /* 0x00: 4 = refilled in blocks of 32 bytes */
    u8 pad04[0x10];
    s32 base;           /* 0x14 */
    s32 next;           /* 0x18: u8 * */
    s32 left;           /* 0x1c */
    u8 pad20[0x2c];
    u8 header[0x40];    /* 0x4c */
} Stream;

extern void *av1_fn_00380c84(void *to, const void *from, s32 size);
extern void av1_fn_0028dd98(s32 size); /* skips bytes */
extern void av1_fn_0028de58(s32 size); /* skips whole blocks */
extern u8 av1_g_00441200[];
#define STREAM ((Stream *)av1_g_00441200)

static __inline__ void skip(s32 size) {
    if (!(STREAM->flags & 4) || (size & 0x1f)) av1_fn_0028dd98(size);
    else av1_fn_0028de58(size);
}

/* Copies the picture header, whose length depends on its flags, and returns where the data after it starts. */
s32 func_0028DC78(s32 *data) {
    const Header *header = (const Header *)PS2_PTR(STREAM->next);
    u16 flags = header->flags;
    s32 size;

    if (flags & 8) size = flags & 2 ? 0x40 : 0x20;
    else size = flags & 2 ? 0x2a : 0xa;
    av1_fn_00380c84(STREAM->header, header, size);
    skip(size);
    *data = STREAM->next;
    return 1;
}
