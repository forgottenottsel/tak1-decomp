#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

enum { BUFFER_SIZE = 0x2000 };

typedef struct {
    s32 failed;     /* 0x00 */
    u8 pad04[4];
    s32 size;       /* 0x08 */
    s32 position;   /* 0x0c */
    s32 handle;     /* 0x10 */
    s32 buffer;     /* 0x14: u8 * */
    s32 used;       /* 0x18 */
} File;

extern s32 av1_fn_0021b0d0(s32 handle, s32 data, s32 size, s32 wait);
extern void *av1_fn_00380c84(void *to, const void *from, s32 size);

static __inline__ s32 smaller(s32 a, s32 b) { s32 r; PS2_MMI_PMINW_NV(r, a, b); return r; }

/* Appends `size` bytes to the file through its 8 KB buffer; returns whether it worked. */
s32 func_00286BD8(File *file, const void *data, s32 size) {
    const u8 *bytes;

    if (file->failed) return 0;
    file->position += size;
    if (file->size < file->position) file->size = file->position;
    bytes = data;
    while (size != 0) {
        s32 part;
        if (file->used == BUFFER_SIZE) {
            if (!av1_fn_0021b0d0(file->handle, file->buffer, BUFFER_SIZE, 0)) return 0;
            file->used = 0;
        }
        part = smaller(BUFFER_SIZE - file->used, size);
        if (part > 0) {
            av1_fn_00380c84((u8 *)PS2_PTR(file->buffer) + file->used, bytes, part);
            size -= part;
            bytes += part;
            file->used += part;
        }
    }
    return 1;
}
