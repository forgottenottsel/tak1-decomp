#include "ps2_types.h"

extern void av1_fn_00286ab0(void *f);
extern s32 av1_fn_0021af68(s32 h, s32 pos);

typedef struct File_286b00 {
    s32 streamed;  /* 0x00 */
    s32 pad04;
    s32 size;      /* 0x08 */
    s32 pos;       /* 0x0c */
    s32 handle;    /* 0x10 */
} File_286b00;

/* fseek: whence 0 = from the position, 1 = from the end, else from the start. Returns 1 if in range. */
s32 func_00286B00(File_286b00 *f, s32 offset, s32 whence) {
    s32 pos;
    av1_fn_00286ab0(f);
    switch (whence) {
    case 0:
        pos = f->pos + offset;
        if (f->size < pos) return 0;
        f->pos = pos;
        break;
    case 1:
        pos = f->size + offset;
        if (f->size < pos) return 0;
        if (pos < 0) return 0;
        f->pos = pos;
        break;
    case 2:
    default:
        if (offset < 0) return 0;
        if (f->size < offset) return 0;
        f->pos = offset;
        break;
    }
    if (f->streamed == 0) av1_fn_0021af68(f->handle, f->pos);
    return 1;
}
